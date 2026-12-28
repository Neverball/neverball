#ifndef ST_COMMON_H
#define ST_COMMON_H

#include "state.h"
#include "key.h"

/*---------------------------------------------------------------------------*/

struct conf_option
{
    char text[16];
    int  value;
};

void conf_slider(int id, const char *text,
                 int token, int value,
                 int *ids, int num);
int  conf_state (int id, const char *label, const char *text, int token);
int  conf_toggle(int id, const char *label, int token, int value,
                 const char *text1, int value1,
                 const char *text0, int value0);
void conf_header(int id, const char *text, int token);
void conf_select(int id, const char *text, int token, int value,
                 const struct conf_option *opts, int num);

void conf_set_toggle(int id, int value);

/*---------------------------------------------------------------------------*/

void common_init(int (*action_fn)(int, int));
int  common_leave(struct state *st, struct state *next, int id, int intent);
void common_paint(int id, float st);
void common_timer(int id, float dt);
void common_point(int id, int x, int y, int dx, int dy);
void common_stick(int id, int a, float v, int bump);
int  common_click(int b, int d);
int  common_keybd(int c, int d);
int  common_buttn(int b, int d);


/*---------------------------------------------------------------------------*/

void conf_common_init(int (*action_fn)(int, int));
int  conf_common_leave(struct state *st, struct state *next, int id, int intent);
void conf_common_paint(int id, float t);
void conf_common_bg_paint(void (*)(float));

/*---------------------------------------------------------------------------*/

/*
 * This is only a common declaration, this module does not implement
 * this state. Check out ball/st_conf.c and putt/st_conf.c instead.
 */
extern struct state st_null;

/*
 * These are actually implemented by this module.
 */
extern struct state st_video;
extern struct state st_display;
extern struct state st_resol;
extern struct state st_lang;
extern struct state st_keyboard;
extern struct state st_joystick;
extern struct state st_loading;

/*---------------------------------------------------------------------------*/

#endif
