#ifndef PLOT
#define PLOT

void plot_scatter(double *x, double *y, unsigned int len, double xmin, double xmax, double ymin, double ymax);
void plot_plot(double *x, double *y, unsigned int len, double xmin, double xmax, double ymin, double ymax);

#ifdef PLOT_IMPL
#define TB_IMPL

#include "termbox2.h"
#include <stdlib.h>
#include <assert.h>

#define tb_check(retval) \
    switch(retval)\
    {\
        case TB_ERR:\
            assert(0 && "an TB_ERR error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_NEED_MORE:\
            assert(0 && "an TB_ERR_NEED_MORE error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_INIT_ALREADY:\
            assert(0 && "an TB_ERR_INIT_ALREADY error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_INIT_OPEN:\
            assert(0 && "an TB_ERR_INIT_OPEN error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_MEM:\
            assert(0 && "an TB_ERR_MEM error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_NO_TERM:\
            assert(0 && "an TB_ERR_NO_TERM error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_NOT_INIT:\
            assert(0 && "an TB_ERR_NOT_INIT error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_OUT_OF_BOUNDS:\
            assert(0 && "an TB_ERR_OUT_OF_BOUNDS error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_RESIZE_IOCTL:\
            assert(0 && "an TB_ERR_RESIZE_IOCTL error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_RESIZE_PIPE:\
            assert(0 && "an TB_ERR_RESIZE_PIPE error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_RESIZE_SIGACTION:\
            assert(0 && "an TB_ERR_RESIZE_SIGACTION error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_POLL:\
            assert(0 && "an TB_ERR_POLL error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_READ:\
            assert(0 && "an TB_ERR_NO_EVENT error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_TCGETATTR:\
            assert(0 && "an TB_ERR_TCGETATTR error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_TCSETATTR:\
            assert(0 && "an TB_ERR_TCSETATTR error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_UNSUPPORTED_TERM:\
            assert(0 && "an TB_ERR_UNSUPPORTED_TERM error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_RESIZE_WRITE:\
            assert(0 && "an TB_ERR_RESIZE_WRITE error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_RESIZE_POLL:\
            assert(0 && "an TB_ERR_RESIZE_POLL error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_RESIZE_READ:\
            assert(0 && "an TB_ERR_RESIZE_READ error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_RESIZE_SSCANF:\
            assert(0 && "an TB_ERR_RESIZE_SSCANF error occurred on received returnvalue " #retval);\
            break;\
        case TB_ERR_CAP_COLLISION:\
            assert(0 && "an TB_ERR_CAP_COLLISION error occurred on received returnvalue " #retval);\
            break;\
        default:\
            break;\
    }

#define FG_COLOR TB_WHITE
#define BG_COLOR TB_BLACK

void plot_scatter(double *x, double *y, unsigned int len, double xmin, double xmax, double ymin, double ymax){
    tb_check(tb_init());
    int width = tb_width();
    int height = tb_height();
    tb_check(width);
    tb_check(height);

    double unit_width = ((double)width)/(xmax - xmin);
    double unit_height = ((double)height)/(ymax - ymin);
    for (unsigned int i = 0; i < len; i++)
    {
        tb_set_cell((int)(unit_width * x[i]), (int)(unit_height * y[i]), '*', FG_COLOR, BG_COLOR);
    }

    tb_check(tb_present());
    sleep(2);
    //TODO: suspending function
    tb_shutdown();
}

void plot_plot(double *x, double *y, unsigned int len, double xmin, double xmax, double ymin, double ymax){
    //TODO: impl
    plot_scatter(x, y, len, xmin, xmax, ymin, ymax);
}
#endif
#endif //PLOT
