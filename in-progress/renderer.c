#define TB_IMPL
#include "termbox2.h"
#include <stdint.h>
#include <stdlib.h>
#include <assert.h>
#include <time.h>
#include <math.h>

#define X_RESOLUTION 2
#define Y_RESOLUTION 4
#define BLANK 0x2800

typedef struct {
    double x;
    double y;
} v2;

static const uint32_t dots[4][2] = 
{
{0x2801, 0x2808},
{0x2802, 0x2810},
{0x2804, 0x2820},
{0x2840, 0x2880}
};

static struct {
    uint32_t *blocks;
    int width_bl;
    int height_bl;
} canvas;

//void dose(int milliseconds)
//{
//    struct timespec ts = {.tv_sec = milliseconds / 1000, .tv_nsec = (milliseconds % 1000) * 1000000};
//    nanosleep(&ts, NULL);
//}

void canvas_clear()
{
    for (int y = 0; y < canvas.height_bl; y++)
    {
        for (int x = 0; x < canvas.width_bl; x++)
        {
            canvas.blocks[y * canvas.width_bl + x] = BLANK;
        }
    }
}

void canvas_init(int width_bl, int height_bl)
{
    canvas.blocks = malloc(width_bl * height_bl * sizeof(*canvas.blocks));
    assert(canvas.blocks != NULL);
    canvas.width_bl = width_bl;
    canvas.height_bl = height_bl;
    canvas_clear();
}

void canvas_render()
{
    for (int y = 0; y < canvas.height_bl; y++)
    {
        for (int x = 0; x < canvas.width_bl; x++)
        {
            tb_set_cell(x,y, canvas.blocks[y * canvas.width_bl + x], TB_WHITE, TB_DEFAULT);
        }
    }
}

void canvas_draw_pixel(int x_px, int y_px) 
{
    const int y_bl = y_px / Y_RESOLUTION;
    const int x_bl = x_px / X_RESOLUTION;
    const int y_ind = y_px % Y_RESOLUTION;
    const int x_ind = x_px % X_RESOLUTION;

    canvas.blocks[y_bl*canvas.width_bl + x_bl] |= dots[y_ind][x_ind];
}

void canvas_draw_line (v2 start, v2 end)
{
    if (start.x > canvas.width_bl) start.x = canvas.width_bl;
    if (start.x < 0) start.x = 0;
    if (start.y > canvas.height_bl) start.y = canvas.height_bl;
    if (start.y < 0) start.y = 0;

    int x0 = round(start.x);
    int y0 = round(start.y);
    int x1 = round(end.x);
    int y1 = round(end.y);

    int dx = abs(x1 - x0);
    int sx = x1 < x0 ? -1 : 1;
    int dy = -1 * abs(y1 - y0);
    int sy = y1 < y0 ? -1 : 1;
    
    int error = dx + dy;

    while (1)
    {
        canvas_draw_pixel(x0, y0);
        int e2 = 2 * error;
        if (e2 >= dy)
        {
            if (x0 == x1) break;
            error = error + dy;
            x0 = x0 + sx;
        }
        if (e2 <= dx)
        {
            if (y0 == y1) break;
            error = error + dx;
            y0 = y0 + sy;
        }
    }
}


int main(void)
{
    tb_init();
    tb_set_input_mode(TB_INPUT_ESC | TB_INPUT_MOUSE);
    int width = tb_width();
    int height = tb_height();
    canvas_init(width, height);

    v2 start = {0,0};
    v2 mouse_pos = {0,0};

    uint64_t ticks = 0;
    int done = 0;
    while (!done)
    {
        struct tb_event ev;
        const int timeout_ms = 10;
        tb_peek_event(&ev, timeout_ms);
        switch(ev.type)
        {
            case TB_EVENT_KEY:
                if (ev.key == TB_KEY_CTRL_C)
                {
                    done = 1;
                }
                break;
            case TB_EVENT_MOUSE:
                if (ev.key == TB_KEY_MOUSE_LEFT)
                {
                    mouse_pos.x = ev.x * X_RESOLUTION;
                    mouse_pos.y = ev.y * Y_RESOLUTION;
                }
                break;
        }

        tb_clear();
        canvas_clear();
        canvas_draw_line(start, mouse_pos);
        canvas_render();
        tb_printf(0,0, TB_WHITE, TB_RED, "tick: %llu", ticks);
        tb_printf(0,1, TB_WHITE, TB_RED, "mouse pos: %f, %f", mouse_pos.x, mouse_pos.y);
        tb_present();
        ticks++;
    }
    tb_shutdown();
}
