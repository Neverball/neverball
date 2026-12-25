/*
 * Copyright (C) 2003 Robert Kooima
 *
 * NEVERBALL is  free software; you can redistribute  it and/or modify
 * it under the  terms of the GNU General  Public License as published
 * by the Free  Software Foundation; either version 2  of the License,
 * or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT  ANY  WARRANTY;  without   even  the  implied  warranty  of
 * MERCHANTABILITY or  FITNESS FOR A PARTICULAR PURPOSE.   See the GNU
 * General Public License for more details.
 */

#include <string.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#include "gui.h"
#include "transition.h"
#include "hud.h"
#include "set.h"
#include "demo.h"
#include "progress.h"
#include "audio.h"
#include "config.h"
#include "util.h"
#include "common.h"
#include "demo_dir.h"
#include "video.h"
#include "key.h"

#include "game_common.h"
#include "game_server.h"
#include "game_client.h"

#include "st_demo.h"
#include "st_title.h"
#include "st_shared.h"

/*---------------------------------------------------------------------------*/

#define DEMO_STEP 10
#define DEMO_DATE_FORMAT _("%b %d %Y, %I:%M:%S %p")

static Array items;

static int first = 0;
static int total = 0;
static int last  = 0;

static int selected = 0;
static int last_viewed = 0;

static int order_by_id = 0;

/*---------------------------------------------------------------------------*/

enum
{
    DEMO_PLAY = GUI_LAST,
    DEMO_SELECT,
    DEMO_ORDER_BY,
};

static void demo_select(int i);

static int demo_action(int tok, int val)
{
    audio_play(AUD_MENU, 1.0f);

    switch (tok)
    {
    case GUI_BACK:
        return exit_state(&st_title);

    case GUI_NEXT:
        first += DEMO_STEP;
        return goto_state(&st_demo);
        break;

    case GUI_PREV:
        first -= DEMO_STEP;
        return exit_state(&st_demo);
        break;

    case DEMO_SELECT:
        demo_select(val);
        break;

    case DEMO_ORDER_BY:
        config_tgl_d(CONFIG_REPLAY_ORDER_BY);
        demo_dir_sort(items, config_get_d(CONFIG_REPLAY_ORDER_BY));
        first = 0;
        goto_state(&st_demo);
        break;

    case DEMO_PLAY:
        if (progress_replay(DIR_ITEM_GET(items, selected)->path))
        {
            last_viewed = selected;
            demo_play_goto(0);
            return goto_state(&st_demo_play);
        }
        break;
    }
    return 1;
}

/*---------------------------------------------------------------------------*/

static struct thumb
{
    int item;
    int row_id;
    // int dot_id;
    int name_id;
    int time_id;
} thumbs[DEMO_STEP];

static int shot_id;
static int name_id;
static int time_id;
static int coin_id;
static int date_id;
static int status_id;
static int player_id;
static int view_id;

static int gui_demo_list(int id)
{
    int jd, kd;
    int j;

    if ((jd = gui_vstack(id)))
    {
        for (j = first; j < first + DEMO_STEP; j++)
        {
            struct thumb *row = &thumbs[j % DEMO_STEP];

            row->item = j;

            if (j < total)
            {
                if ((kd = gui_hstack(jd)))
                {
                    // row->dot_id = gui_label(kd, GUI_CROSS, GUI_TNY,
                    //                         gui_red, gui_red);

                    row->time_id = gui_clock(kd, 35000, GUI_TNY);

                    gui_set_color(row->time_id, gui_wht, gui_wht);

                    row->name_id = gui_label(kd, "00000000000000000",
                                             GUI_SML, gui_wht, gui_wht);

                    if (row->name_id)
                    {
                        gui_set_trunc(row->name_id, TRUNC_TAIL);
                        gui_set_align(row->name_id, ALIGN_LEFT);
                        gui_set_fill(row->name_id);
                    }

                    gui_set_rect(kd, GUI_ALL);
                    gui_set_state(kd, DEMO_SELECT, j);

                    row->row_id = kd;
                }
            }
            else
            {
                gui_label(jd, " ", GUI_SML, 0, 0);

                row->row_id  = 0;
                // row->dot_id  = 0;
                row->name_id = 0;
                row->time_id = 0;
            }
        }

        gui_filler(jd);

        gui_set_fill(jd);
    }

    return jd;
}

static int gui_demo_details(int id)
{
    const int w = video.device_w;
    const int h = video.device_h;
    const int ww = MIN(w, h) * 2 / 6;
    const int hh = ww / 4 * 3;

    const char *status;
    int jd, kd, ld, md, nd;
    int s;

    /* Find the longest status string. */

    for (status = "", s = GAME_NONE; s < GAME_MAX; s++)
        if (strlen(status_to_str(s)) > strlen(status))
            status = status_to_str(s);

    if ((jd = gui_vstack(id)))
    {
        shot_id = gui_image(jd, " ", ww, hh);

        gui_space(jd);

        if ((kd = gui_vstack(jd)))
        {
            if ((name_id = gui_label(kd, " ", GUI_TNY, gui_yel, gui_wht)))
            {
                gui_set_trunc(name_id, TRUNC_TAIL);
                gui_set_align(name_id, ALIGN_LEFT);
            }

            if ((date_id = gui_label(kd, date_to_str(time(NULL), DEMO_DATE_FORMAT),
                                     GUI_TNY, gui_wht, gui_wht)))
            {
                gui_set_trunc(date_id, TRUNC_TAIL);
                gui_set_align(date_id, ALIGN_LEFT);
            }

            if ((ld = gui_hstack(kd)))
            {
                if ((md = gui_hstack(ld)))
                {
                    coin_id = gui_count(md, 123, GUI_TNY);

                    nd = gui_label(md, _("Coins"), GUI_TNY, 0, 0);
                    gui_set_fill(nd);

                    gui_set_color(coin_id, gui_wht, gui_wht);
                    gui_set_align(coin_id, ALIGN_RIGHT);
                }

                gui_filler(ld);

                if ((md = gui_hstack(ld)))
                {
                    time_id = gui_clock(md, 35000, GUI_TNY);

                    nd = gui_label(md, _("Time"), GUI_TNY, 0, 0);
                    gui_set_fill(nd);

                    gui_set_color(time_id, gui_wht, gui_wht);
                }
            }

            if ((ld = gui_hstack(kd)))
            {
                if ((status_id = gui_label(ld, status, GUI_TNY, gui_red, gui_red)))
                {
                    gui_set_align(status_id, ALIGN_RIGHT);
                    gui_set_fill(status_id);
                }

                gui_space(ld);

                if ((md = gui_label(ld, _("Status"), GUI_TNY, 0, 0)))
                    gui_set_align(md, ALIGN_LEFT);
            }

            if ((ld = gui_hstack(kd)))
            {
                if ((player_id = gui_label(ld, " ", GUI_TNY, gui_wht, gui_wht)))
                {
                    gui_set_trunc(player_id, TRUNC_TAIL);
                    gui_set_align(player_id, ALIGN_RIGHT);
                    gui_set_fill(player_id);
                }

                gui_space(ld);

                if ((md = gui_label(ld, _("Player"), GUI_TNY, 0, 0)))
                    gui_set_align(md, ALIGN_LEFT);
            }

            gui_set_rect(kd, GUI_ALL);
        }

        gui_space(jd);

        if ((kd = gui_hstack(jd)))
        {
            view_id = gui_start_icon(kd, GUI_TRIANGLE_RIGHT, gui_grn, _("View"),
                                     GUI_SML, DEMO_PLAY, 0);
            gui_filler(kd);
        }

        gui_filler(jd);
    }

    return jd;
}

static void gui_demo_list_update(void)
{
    struct dir_item *item;
    struct demo *demo;
    int i;

    for (i = 0; i < ARRAYSIZE(thumbs); i++)
    {
        if (!thumbs[i].row_id)
            continue;

        item = DIR_ITEM_GET(items, thumbs[i].item);
        demo = item->data;

        gui_set_label(thumbs[i].name_id, demo ? demo->name : base_name(item->path));

        if (demo)
        {
            // const GLubyte *c = (demo->status == GAME_GOAL) ? gui_grn : gui_red;
            // const char *dot = (demo->status == GAME_GOAL) ? GUI_CHECKMARK : GUI_CROSS;

            gui_set_clock(thumbs[i].time_id, demo->timer);
            // gui_set_color(thumbs[i].dot_id, c, c);
            // gui_set_label(thumbs[i].dot_id, dot);
        }
        else
        {
            gui_set_clock(thumbs[i].time_id, -1);
        }
    }
}

static void gui_demo_details_update(int i)
{
    const struct demo *d;

    if (!total)
        return;

    d = DEMO_GET(items, i < total ? i : 0);

    if (!d)
    {
        gui_set_image(shot_id, NULL);
        gui_set_label(name_id, _("INVALID REPLAY DATA"));
        gui_set_color(name_id, gui_red, gui_red);
        gui_set_label(date_id, "");
        gui_set_label(player_id, "");
        gui_set_label(status_id, "");
        gui_set_count(coin_id, -1);
        gui_set_clock(time_id, -1);
        return;
    }

    gui_set_image(shot_id,   d->shot);
    gui_set_label(name_id, d->name);
    gui_set_color(name_id, gui_yel, gui_wht);
    gui_set_label(date_id,   date_to_str(d->date, DEMO_DATE_FORMAT));
    gui_set_label(player_id, d->player);

    if (d->status == GAME_GOAL)
        gui_set_color(status_id, gui_grn, gui_grn);
    else
        gui_set_color(status_id, gui_red, gui_red);

    gui_set_label(status_id, status_to_str(d->status));
    gui_set_count(coin_id, d->coins);
    gui_set_clock(time_id, d->timer);
}

static void demo_select(int demo)
{
    if (selected >= first && selected <= last && thumbs[selected % DEMO_STEP].row_id)
        gui_set_hilite(thumbs[selected % DEMO_STEP].row_id, 0);

    selected = demo;

    if (selected >= first && selected <= last && thumbs[selected % DEMO_STEP].row_id)
        gui_set_hilite(thumbs[selected % DEMO_STEP].row_id, 1);

    gui_demo_details_update(demo);
}

/*---------------------------------------------------------------------------*/

static int demo_gui(void)
{
    int id, jd, kd;

    if (total)
    {
        if ((id = gui_vstack(0)))
        {
            if ((jd = gui_hstack(id)))
            {
                gui_label(jd, _("Select Replay"), GUI_SML, 0, 0);
                gui_filler(jd);

                order_by_id = gui_state(jd, _("A-Z"), GUI_TNY, DEMO_ORDER_BY, 1);

                if (config_get_d(CONFIG_REPLAY_ORDER_BY) == 1)
                    gui_toggle(order_by_id);

                gui_space(jd);

                gui_navig(jd, total, first, DEMO_STEP);
            }

            if ((jd = gui_vstack(id)))
            {
                gui_space(jd);

                if ((kd = gui_hstack(jd)))
                {
                    gui_demo_details(kd);

                    gui_space(kd);

                    gui_demo_list(kd);
                }
            }

            gui_layout(id, 0, 0);

            gui_demo_list_update();
            demo_select(first);
        }
    }
    else
    {
        if ((id = gui_vstack(0)))
        {
            gui_label(id, _("No Replays"), GUI_MED, 0, 0);
            gui_space(id);
            gui_state(id, _("Back"), GUI_SML, GUI_BACK, 0);

            gui_layout(id, 0, 0);
        }
    }

    int active = gui_active();

    if (gui_token(active) == DEMO_SELECT)
        gui_demo_details_update(gui_value(active));

    return id;
}

static int demo_enter(struct state *st, struct state *prev, int intent)
{
    game_server_free(NULL);

    if (!items || (prev == &st_demo_del))
    {
        if (items)
        {
            demo_dir_free(items);
            items = NULL;
        }

        items = demo_dir_scan();
        total = array_len(items);
    }

    first       = first < total ? first : 0;
    last        = MIN(first + DEMO_STEP - 1, total - 1);
    last_viewed = MIN(MAX(first, last_viewed), last);

    if (total)
        demo_dir_load(items, first, last);

    audio_music_fade_to(0.5f, "bgm/inter.ogg");

    if (prev == &st_demo)
        return transition_page(demo_gui(), 1, intent);

    return transition_slide(demo_gui(), 1, intent);
}

static int demo_leave(struct state *st, struct state *next, int id, int intent)
{
    if (next == &st_title)
    {
        demo_dir_free(items);
        items = NULL;
    }

    if (next == &st_demo)
        return transition_page(id, 0, intent);

    return transition_slide(id, 0, intent);
}

static void demo_timer(int id, float dt)
{
    gui_timer(id, dt);
}

static void demo_point(int id, int x, int y, int dx, int dy)
{
    int jd;

    if ((jd = gui_point(id, x, y)))
    {
        const int token = gui_token(jd);
        const int value = gui_value(jd);

        if (token == DEMO_SELECT)
            gui_demo_details_update(value);
        else
            gui_demo_details_update(selected);

        gui_pulse(jd, 1.2f);
    }
}

static void demo_stick(int id, int a, float v, int bump)
{
    int jd;

    if ((jd = gui_stick(id, a, v, bump)))
    {
        const int token = gui_token(jd);
        const int value = gui_value(jd);

        if (token == DEMO_SELECT)
            gui_demo_details_update(value);
        else
            gui_demo_details_update(selected);

        gui_pulse(jd, 1.2f);
    }
}

static int demo_keybd(int c, int d)
{
    if (d)
    {
        if (c == KEY_EXIT)
            return demo_action(GUI_BACK, 0);
    }
    return 1;
}

static int demo_buttn(int b, int d)
{
    if (d)
    {
        int active = gui_active();

        if (config_tst_d(CONFIG_JOYSTICK_BUTTON_A, b))
        {
            if (total)
            {
                int token = gui_token(active);
                int value = gui_value(active);

                if (token == DEMO_SELECT && value == selected)
                    return demo_action(DEMO_PLAY, 0);
                else
                    return demo_action(token, value);
            }
            else
                return demo_action(GUI_BACK, 0);
        }

        if (config_tst_d(CONFIG_JOYSTICK_BUTTON_B, b))
            return demo_action(GUI_BACK, 0);
        if (config_tst_d(CONFIG_JOYSTICK_BUTTON_L1, b) && first > 0)
            return demo_action(GUI_PREV, 0);
        if (config_tst_d(CONFIG_JOYSTICK_BUTTON_R1, b) && first + DEMO_STEP < total)
            return demo_action(GUI_NEXT, 0);
    }
    return 1;
}

/*---------------------------------------------------------------------------*/

static int standalone;
static int demo_paused;
static int show_hud;
static int check_compat;
static int speed;
static int transition;

static float prelude;

void demo_play_goto(int s)
{
    standalone   = s;
    check_compat = 1;
}

static int demo_play_gui(void)
{
    int id;

    if ((id = gui_vstack(0)))
    {
        gui_label(id, _("Replay"), GUI_LRG, gui_blu, gui_grn);
        gui_layout(id, 0, 0);
        gui_pulse(id, 1.2f);
    }

    return id;
}

static int demo_play_enter(struct state *st, struct state *prev, int intent)
{
    int id;

    video_hide_cursor();

    if (demo_paused)
    {
        demo_paused = 0;
        prelude = 0;
        audio_music_fade_in(0.5f);
        hud_show(0.0f);
        return 0;
    }

    /*
     * Post-1.5.1 replays include view data in the first update, this
     * line is currently left in for compatibility with older replays.
     */
    game_client_fly(0.0f);

    if (check_compat && !game_compat_map)
    {
        goto_state(&st_demo_compat);
        return 0;
    }

    prelude = 1.0f;

    speed = SPEED_NORMAL;
    demo_replay_speed(speed);
    show_hud = 1;
    hud_update(0);
    hud_show(0.9f);
    transition = 0;

    id = demo_play_gui();
    gui_slide(id, GUI_E | GUI_FLING | GUI_EASE_BACK, 0, 0.5f, 0);
    return id;
}

static int demo_play_leave(struct state *st, struct state *next, int id, int intent)
{
    video_show_cursor();
    gui_delete(id);
    return 0;
}

static void demo_play_paint(int id, float t)
{
    game_client_draw(0, t);

    if (show_hud)
        hud_paint();

    gui_paint(id);
}

static void demo_play_timer(int id, float dt)
{
    game_step_fade(dt);
    gui_timer(id, dt);
    hud_timer(dt);

    if (time_state() >= 1.0f && !transition)
    {
        gui_slide(id, GUI_W | GUI_FLING | GUI_EASE_BACK | GUI_BACKWARD, 0, 0.6f, 0);
        transition = 1;
    }

    /* Pause briefly before starting playback. */

    if (time_state() < prelude)
        return;

    if (!demo_replay_step(dt))
    {
        demo_paused = 0;
        goto_state(&st_demo_end);
    }
    else
    {
        progress_step();
        game_client_blend(demo_replay_blend());
    }
}

static void set_speed(int d)
{
    if (d > 0) speed = SPEED_UP(speed);
    if (d < 0) speed = SPEED_DN(speed);

    demo_replay_speed(speed);
    hud_speed_pulse(speed);
}

static void demo_play_stick(int id, int a, float v, int bump)
{
    if (!bump)
        return;

    if (config_tst_d(CONFIG_JOYSTICK_AXIS_Y0, a))
    {
        if (v < 0) set_speed(+1);
        if (v > 0) set_speed(-1);
    }
}

static void demo_play_wheel(int x, int y)
{
    if (y > 0) set_speed(+1);
    if (y < 0) set_speed(-1);
}

static int demo_play_keybd(int c, int d)
{
    if (d)
    {
        if (KEY_IS_PAUSE(c))
        {
            demo_paused = 1;
            return goto_state(&st_demo_end);
        }

        if (c == KEY_POSE)
            show_hud = !show_hud;
    }
    return 1;
}

static int demo_play_buttn(int b, int d)
{
    if (d)
    {
        if (config_tst_d(CONFIG_JOYSTICK_BUTTON_A, b) ||
            config_tst_d(CONFIG_JOYSTICK_BUTTON_B, b) ||
            config_tst_d(CONFIG_JOYSTICK_BUTTON_START, b))
        {
            demo_paused = 1;
            return goto_state(&st_demo_end);
        }
    }
    return 1;
}

/*---------------------------------------------------------------------------*/

enum
{
    DEMO_KEEP = GUI_LAST,
    DEMO_DEL,
    DEMO_QUIT,
    DEMO_REPLAY,
    DEMO_CONTINUE
};

static int demo_end_action(int tok, int val)
{
    audio_play(AUD_MENU, 1.0f);

    switch (tok)
    {
    case DEMO_DEL:
        demo_paused = 0;
        return goto_state(&st_demo_del);
    case DEMO_KEEP:
        demo_paused = 0;
        demo_replay_stop(0);
        return goto_state(&st_demo);
    case DEMO_QUIT:
        demo_replay_stop(0);
        return 0;
    case DEMO_REPLAY:
        demo_replay_stop(0);
        progress_replay(curr_demo());
        return goto_state(&st_demo_play);
    case DEMO_CONTINUE:
        return goto_state(&st_demo_play);
    }
    return 1;
}

static int demo_end_gui(void)
{
    int id, jd, kd;

    if ((id = gui_vstack(0)))
    {
        if (demo_paused)
            kd = gui_label(id, _("Replay Paused"), GUI_MED, gui_gry, gui_red);
        else
            kd = gui_label(id, _("Replay Ends"),   GUI_MED, gui_gry, gui_red);

        gui_space(id);

        if ((jd = gui_harray(id)))
        {
            if (standalone)
            {
                gui_start(jd, _("Exit"), GUI_SML, DEMO_QUIT, 0);
            }
            else
            {
                gui_start(jd, _("Keep"), GUI_SML, DEMO_KEEP, 0);
                gui_state(jd, _("Delete"), GUI_SML, DEMO_DEL, 0);
            }

            if (demo_paused)
                gui_start(jd, _("Continue"), GUI_SML, DEMO_CONTINUE, 0);
            else
                gui_state(jd, _("Repeat"),   GUI_SML, DEMO_REPLAY,   0);
        }

        gui_pulse(kd, 1.2f);
        gui_layout(id, 0, 0);
    }

    return id;
}

static int demo_end_enter(struct state *st, struct state *prev, int intent)
{
    audio_music_fade_out(demo_paused ? 0.2f : 2.0f);

    hud_hide();

    return transition_slide(demo_end_gui(), 1, intent);
}

static void demo_end_paint(int id, float t)
{
    game_client_draw(0, t);
    gui_paint(id);
    hud_paint();
}

static void demo_end_timer(int id, float dt)
{
    game_step_fade(dt);
    gui_timer(id, dt);
    hud_timer(dt);
}

static int demo_end_keybd(int c, int d)
{
    if (d)
    {
        if (KEY_IS_PAUSE(c))
        {
            if (demo_paused)
                return demo_end_action(DEMO_CONTINUE, 0);
            else if (c == KEY_EXIT)
                return demo_end_action(standalone ? DEMO_QUIT : DEMO_KEEP, 0);
        }
    }
    return 1;
}

static int demo_end_buttn(int b, int d)
{
    if (d)
    {
        int active = gui_active();

        if (config_tst_d(CONFIG_JOYSTICK_BUTTON_A, b))
            return demo_end_action(gui_token(active), gui_value(active));

        if (demo_paused)
        {
            if (config_tst_d(CONFIG_JOYSTICK_BUTTON_B, b) ||
                config_tst_d(CONFIG_JOYSTICK_BUTTON_START, b))
                return demo_end_action(DEMO_CONTINUE, 0);
        }
        else
        {
            if (config_tst_d(CONFIG_JOYSTICK_BUTTON_B, b))
                return demo_end_action(standalone ? DEMO_QUIT : DEMO_KEEP, 0);
        }
    }
    return 1;
}

/*---------------------------------------------------------------------------*/

static int demo_del_action(int tok, int val)
{
    audio_play(AUD_MENU, 1.0f);
    demo_replay_stop(tok == DEMO_DEL);
    return tok == GUI_BACK ? exit_state(&st_demo) : goto_state(&st_demo);
}

static int demo_del_gui(void)
{
    int id, jd, kd;

    if ((id = gui_vstack(0)))
    {
        kd = gui_label(id, _("Delete Replay?"), GUI_MED, gui_red, gui_red);

        if ((jd = gui_harray(id)))
        {
            gui_start(jd, _("Keep"),   GUI_SML, DEMO_KEEP, 0);
            gui_state(jd, _("Delete"), GUI_SML, DEMO_DEL,  0);
        }

        gui_pulse(kd, 1.2f);
        gui_layout(id, 0, 0);
    }

    return id;
}

static int demo_del_enter(struct state *st, struct state *prev, int intent)
{
    audio_music_fade_out(2.0f);

    return transition_slide(demo_del_gui(), 1, intent);
}

static int demo_del_keybd(int c, int d)
{
    if (d)
    {
        if (c == KEY_EXIT)
            return demo_del_action(GUI_BACK, 0);
    }
    return 1;
}

static int demo_del_buttn(int b, int d)
{
    if (d)
    {
        int active = gui_active();

        if (config_tst_d(CONFIG_JOYSTICK_BUTTON_A, b))
            return demo_del_action(gui_token(active), gui_value(active));
        if (config_tst_d(CONFIG_JOYSTICK_BUTTON_B, b))
            return demo_del_action(DEMO_KEEP, 0);
    }
    return 1;
}

/*---------------------------------------------------------------------------*/

static int demo_compat_gui(void)
{
    int id;

    if ((id = gui_vstack(0)))
    {
        gui_label(id, _("Warning!"), GUI_MED, 0, 0);
        gui_space(id);
        gui_multi(id, _("The current replay was recorded with a\n"
                        "different (or unknown) version of this level.\n"
                        "Be prepared to encounter visual errors.\n"),
                  GUI_SML, gui_wht, gui_wht);

        gui_layout(id, 0, 0);
    }

    return id;
}

static int demo_compat_enter(struct state *st, struct state *prev, int intent)
{
    check_compat = 0;

    return transition_slide(demo_compat_gui(), 1, intent);
}

static void demo_compat_timer(int id, float dt)
{
    game_step_fade(dt);
    gui_timer(id, dt);
}

static int demo_compat_keybd(int c, int d)
{
    if (d)
    {
        if (c == KEY_EXIT)
            return goto_state(&st_demo_end);
    }
    return 1;
}

static int demo_compat_buttn(int b, int d)
{
    if (d)
    {
        if (config_tst_d(CONFIG_JOYSTICK_BUTTON_A, b))
            return goto_state(&st_demo_play);
        if (config_tst_d(CONFIG_JOYSTICK_BUTTON_B, b))
            return goto_state(&st_demo_end);
    }
    return 1;
}

/*---------------------------------------------------------------------------*/

struct state st_demo = {
    demo_enter,
    demo_leave,
    shared_paint,
    demo_timer,
    demo_point,
    demo_stick,
    shared_angle,
    shared_click,
    demo_keybd,
    demo_buttn
};

struct state st_demo_play = {
    demo_play_enter,
    demo_play_leave,
    demo_play_paint,
    demo_play_timer,
    NULL,
    demo_play_stick,
    NULL,
    shared_click_basic,
    demo_play_keybd,
    demo_play_buttn,
    demo_play_wheel
};

struct state st_demo_end = {
    demo_end_enter,
    shared_leave,
    demo_end_paint,
    demo_end_timer,
    shared_point,
    shared_stick,
    shared_angle,
    shared_click,
    demo_end_keybd,
    demo_end_buttn
};

struct state st_demo_del = {
    demo_del_enter,
    shared_leave,
    shared_paint,
    shared_timer,
    shared_point,
    shared_stick,
    shared_angle,
    shared_click,
    demo_del_keybd,
    demo_del_buttn
};

struct state st_demo_compat = {
    demo_compat_enter,
    shared_leave,
    shared_paint,
    demo_compat_timer,
    shared_point,
    shared_stick,
    shared_angle,
    shared_click_basic,
    demo_compat_keybd,
    demo_compat_buttn
};
