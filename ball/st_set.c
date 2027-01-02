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

#include "gui.h"
#include "transition.h"
#include "set.h"
#include "progress.h"
#include "audio.h"
#include "config.h"
#include "util.h"
#include "common.h"
#include "key.h"

#include "game_common.h"
#include "game_client.h"

#include "st_set.h"
#include "st_title.h"
#include "st_start.h"
#include "st_shared.h"
#include "st_common.h"

/*---------------------------------------------------------------------------*/

#define SET_STEP 6
#define SET_PAGE(id) (((id) / SET_STEP) * SET_STEP)

static int total = 0;
static int first = 0;

static int shot_id;
static int desc_id;

static int do_init = 1;

enum
{
    SET_SELECT = GUI_LAST
};

static int set_action(int tok, int val)
{
    int f = 0;

    audio_play(AUD_MENU, 1.0f);

    switch (tok)
    {
    case GUI_BACK:
        set_quit();
        return exit_state(&st_title);
        break;

    case GUI_PREV:

        f = MAX(0, first - SET_STEP);
        f = SET_PAGE(f);

        if (first != f)
        {
            first = f;
            do_init = 0;
            return exit_state(&st_set);
        }

        break;

    case GUI_NEXT:

        f = MIN(first + SET_STEP, total - 1);
        f = SET_PAGE(f);

        if (first != f)
        {
            first = f;
            do_init = 0;
            return goto_state(&st_set);
        }

        break;

    case SET_SELECT:
        set_goto(val);
        return goto_state(&st_start);
        break;
    }

    return 1;
}

static void gui_set(int id, int i)
{
    if (set_exists(i))
    {
        int name_id;

        if (i % SET_STEP == 0)
            name_id = gui_start(id, "IJKLMNOPQRSTUVWXYZ", GUI_SML, SET_SELECT, i);
        else
            name_id = gui_state(id, "IJKLMNOPQRSTUVWXYZ", GUI_SML, SET_SELECT, i);

        gui_set_trunc(name_id, TRUNC_TAIL);
        gui_set_label(name_id, set_name(i));
    }
    else
        gui_label(id, "", GUI_SML, 0, 0);
}

static int set_gui(void)
{
    int w = video.device_w;
    int h = video.device_h;

    int id, jd, kd, ld;

    int i;

    if ((id = gui_vstack(0)))
    {
        if ((jd = gui_hstack(id)))
        {
            gui_label(jd, _("Level Set"), GUI_SML, gui_yel, gui_red);
            gui_filler(jd);
            gui_navig(jd, total, first, SET_STEP);
        }

        if ((jd = gui_vstack(id)))
        {
            gui_space(jd);

            if ((kd = gui_harray(jd)))
            {
                const int ww = MIN(w, h) * 7 / 12;
                const int hh = ww / 4 * 3;

                shot_id = gui_image(kd, set_shot(first), ww, hh);

                if ((ld = gui_varray(kd)))
                {
                    for (i = first; i < first + SET_STEP; i++)
                        gui_set(ld, i);
                }
            }

            gui_space(jd);

            desc_id = gui_multi(jd, " \n \n \n \n \n", GUI_SML, gui_yel, gui_wht);
        }

        gui_layout(id, 0, 0);
    }

    return id;
}

static int set_enter(struct state *st, struct state *prev, int intent)
{
    common_init(set_action);

    if (do_init)
    {
        total = set_init();
        first = MIN(first, total - 1);
        first = SET_PAGE(first);

        audio_music_fade_to(0.5f, "bgm/inter.ogg");
        audio_play(AUD_START, 1.f);
    }
    else do_init = 1;

    if (prev == &st_set)
        return transition_page(set_gui(), 1, intent);

    return transition_slide(set_gui(), 1, intent);
}

static int set_leave(struct state *st, struct state *next, int id, int intent)
{
    if (next == &st_set)
        return transition_page(id, 0, intent);

    return transition_slide(id, 0, intent);
}

static void set_paint(int id, float t)
{
    game_client_draw(0, t);
    gui_paint(id);
}

static void set_over(int i)
{
    gui_set_image(shot_id, set_shot(i));
    gui_set_multi(desc_id, set_desc(i));
}

static void set_point(int id, int x, int y, int dx, int dy)
{
    int jd = shared_point_basic(id, x, y);

    if (jd && gui_token(jd) == SET_SELECT)
        set_over(gui_value(jd));
}

static void set_stick(int id, int a, float v, int bump)
{
    int jd = shared_stick_basic(id, a, v, bump);

    if (jd && gui_token(jd) == SET_SELECT)
        set_over(gui_value(jd));
}

/*---------------------------------------------------------------------------*/

struct state st_set = {
    set_enter,
    set_leave,
    set_paint,
    common_timer,
    set_point,
    set_stick,
    NULL,
    common_click,
    common_keybd,
    common_buttn
};
