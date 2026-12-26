/*
 * OpenPak HOME rescue payload, test version.
 * It only shows its menu: nothing on the SD card is changed.
 * Works by touch or with the volume and power buttons.
 *
 * Start-up and payload launching follow hekate's bootloader/main.c:
 * Copyright (c) 2018 naehrwert, Copyright (c) 2018-2026 CTCaer
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms and conditions of the GNU General Public License,
 * version 2, as published by the Free Software Foundation.
 */
#include <string.h>
#include <bdk.h>
#include <input/touch.h>
#include "art.h"

extern void pivot_stack(u32 stack_top);

// Same addresses hekate uses to start another payload.
#define RELOC_META_OFF      0x7C
#define PATCHED_RELOC_SZ    0x94
#define PATCHED_RELOC_STACK 0x40007000
#define PATCHED_RELOC_ENTRY 0x40010000
#define EXT_PAYLOAD_ADDR    0xC0000000
#define RCM_PAYLOAD_ADDR    (EXT_PAYLOAD_ADDR + ALIGN(PATCHED_RELOC_SZ, 0x10))

#define SCREEN_W 1280
#define SCREEN_H 720
#define CARD     280
#define IDLE_MS  180000 // Power off after three minutes without a button.

enum { ITEM_DISABLE, ITEM_HEKATE, ITEM_OFF, ITEM_COUNT };
static const u16 card_x[ITEM_COUNT] = {130, 500, 870};
static const u16 card_y = 230;

static u32 *fb;

// The panel is portrait (720x1280), the console is held in landscape.
static inline void px(u32 x, u32 y, u32 color) { fb[(SCREEN_W - 1 - x) * SCREEN_H + y] = color; }

static void image(const u8 *rle, u32 len, const u32 *pal, u32 w, u32 x0, u32 y0)
{
	u32 x = 0, y = 0;
	for (u32 i = 0; i < len; i++)
	{
		u32 color = pal[rle[i] & 31], n = rle[i] >> 5;
		if (!n)
			n = rle[++i] + 7;

		while (n--)
		{
			px(x0 + x, y0 + y, color);
			if (++x == w)
			{
				x = 0;
				y++;
			}
		}
	}
}

#define IMAGE(name, constant, x, y) image(name##_rle, sizeof(name##_rle), name##_pal, constant##_W, x, y)

// Six colour steps around the wheel, without floating point.
static u32 wheel(u32 pos)
{
	u32 p = (pos % 560) * 6, step = p / 560, f = (p % 560) * 178 / 560;
	u32 lo = 77, up = lo + f, down = 255 - f;
	switch (step)
	{
	case 0:  return 0xFF000000 | (255 << 16) | (up << 8) | lo;
	case 1:  return 0xFF000000 | (down << 16) | (255 << 8) | lo;
	case 2:  return 0xFF000000 | (lo << 16) | (255 << 8) | up;
	case 3:  return 0xFF000000 | (lo << 16) | (down << 8) | 255;
	case 4:  return 0xFF000000 | (up << 16) | (lo << 8) | 255;
	default: return 0xFF000000 | (255 << 16) | (lo << 8) | down;
	}
}

// Ring around a card; on = false paints it back to the background.
static void ring(u32 item, bool on)
{
	for (u32 o = 5; o < 11; o++)
	{
		u32 x0 = card_x[item] - o, y0 = card_y - o, side = CARD - 1 + 2 * o;
		for (u32 k = 0; k <= side; k++)
		{
			u32 bg = main_screen_pal[main_screen_rle[0] & 31];
			px(x0 + k, y0,        on ? wheel(k) : bg);
			px(x0 + k, y0 + side, on ? wheel(k + side) : bg);
			px(x0,        y0 + k, on ? wheel(k) : bg);
			px(x0 + side, y0 + k, on ? wheel(side + k) : bg);
		}
	}
}

static void draw_menu(u32 sel)
{
	IMAGE(main_screen, MAIN_SCREEN, 0, 0);
	ring(sel, true);
}

static bool touch_ok;

// Wait for all buttons to be let go, then for the next button or tap. 0 after IDLE_MS.
// A tap counts when the finger is lifted; its place is returned in tx, ty.
#define INPUT_TAP 0x80
static u8 next_input(u32 *tx, u32 *ty)
{
	while (btn_read())
		msleep(10);

	touch_event_t touch = {0};
	bool down = false;
	u32 start = get_tmr_ms();
	while (get_tmr_ms() - start < IDLE_MS)
	{
		u8 btn = btn_read();
		if (btn)
		{
			msleep(30);
			return btn;
		}

		if (touch_ok && !touch_poll(&touch))
		{
			if (touch.touch)
			{
				down = true;
				*tx = touch.x;
				*ty = touch.y;
				start = get_tmr_ms();
			}
			else if (down && !touch.finger)
				return INPUT_TAP;
		}
		msleep(10);
	}

	return 0;
}

static int card_at(u32 x, u32 y)
{
	for (u32 i = 0; i < ITEM_COUNT; i++)
		if (x >= card_x[i] && x < card_x[i] + CARD && y >= card_y && y < card_y + CARD)
			return i;

	return -1;
}

static void power_off(void)
{
	if (touch_ok)
		touch_power_off();
	sd_end();
	power_set_state(POWER_OFF_RESET);
}

// Test aid: one square at the top right per finished step. If starting hekate hangs, the
// number of squares says where. A black screen means all steps were done.
static void step(u32 n)
{
	for (u32 x = 0; x < 16; x++)
		for (u32 y = 0; y < 16; y++)
			px(SCREEN_W - 180 + n * 24 + x, 40 + y, 0xFF4ED3C4);
	msleep(200);
}

// Start hekate again. Only returns if that was not possible.
static void back_to_hekate(void)
{
	u32 size = 0;

	// Let go of the button first: hekate reads the buttons while it starts.
	while (btn_read())
		msleep(10);
	step(0);

	if (sd_mount())
		return;

	// What Atmosphère reboots into, usually hekate; hekate's own copy otherwise.
	void *buf = sd_file_read("atmosphere/reboot_payload.bin", &size);
	if (!buf)
		buf = sd_file_read("bootloader/update.bin", &size);
	if (!buf)
		return;
	if (size > 0x30000)
	{
		free(buf);
		return;
	}
	step(1);
	if (touch_ok)
		touch_power_off();
	touch_ok = false;
	step(2);
	sd_end();
	step(3);

	memcpy((void *)RCM_PAYLOAD_ADDR, buf, size);

	memcpy((u8 *)EXT_PAYLOAD_ADDR, (u8 *)IPL_LOAD_ADDR, PATCHED_RELOC_SZ);
	volatile reloc_meta_t *relocator = (reloc_meta_t *)(EXT_PAYLOAD_ADDR + RELOC_META_OFF);
	relocator->start = PATCHED_RELOC_ENTRY - ALIGN(PATCHED_RELOC_SZ, 0x10);
	relocator->stack = PATCHED_RELOC_STACK;
	relocator->end   = PATCHED_RELOC_ENTRY + ALIGN(size, 0x10);
	relocator->ep    = PATCHED_RELOC_ENTRY;

	hw_deinit(false);

	void (*payload)() = (void *)EXT_PAYLOAD_ADDR;
	(*payload)();
}

static void show_dialog_test(void)     { IMAGE(dlg_test, DLG_TEST, (SCREEN_W - DLG_TEST_W) / 2, 220); }
static void show_dialog_nohekate(void) { IMAGE(dlg_nohekate, DLG_NOHEKATE, (SCREEN_W - DLG_NOHEKATE_W) / 2, 220); }

void ipl_main()
{
	hw_init();
	pivot_stack(IPL_LOAD_ADDR);
	heap_init((void *)IPL_HEAP_START);

	display_init();
	bpmp_clk_rate_set(BPMP_CLK_DEFAULT_BOOST);
	sd_mount();

	fb = display_init_window_a_pitch();
	gfx_init_ctxt(fb, SCREEN_H, SCREEN_W, SCREEN_H);
	gfx_con_init();

	u32 sel = ITEM_DISABLE;
	draw_menu(sel);

	display_backlight_pwm_init();
	display_backlight_brightness(100, 1000);

	touch_ok = !touch_power_on();

	while (true)
	{
		u32 tx = 0, ty = 0;
		u8 btn = next_input(&tx, &ty);

		if (!btn)
			power_off();

		if (btn == INPUT_TAP)
		{
			int hit = card_at(tx, ty);
			if (hit < 0)
				continue;
			ring(sel, false);
			sel = hit;
			ring(sel, true);
		}
		else if (btn & (BTN_VOL_UP | BTN_VOL_DOWN))
		{
			ring(sel, false);
			sel = (sel + ((btn & BTN_VOL_UP) ? 1 : ITEM_COUNT - 1)) % ITEM_COUNT;
			ring(sel, true);
			continue;
		}
		else if (!(btn & BTN_POWER))
			continue;

		if (sel == ITEM_OFF)
			power_off();

		if (sel == ITEM_HEKATE)
		{
			back_to_hekate();
			show_dialog_nohekate();
		}
		else
			show_dialog_test();

		do
		{
			btn = next_input(&tx, &ty);
			if (!btn)
				power_off();
		} while (btn != INPUT_TAP && !(btn & BTN_POWER));
		draw_menu(sel);
	}
}
