#ifndef TESTING_H
#define TESTING_H
#include <setjmp.h>
#include <signal.h>
#include <stdlib.h>
#include <stdio.h>

#define TAB "    "
#define SUCCESS_MSG " SUCCESS\n"
#define FAILURE_MSG " FAIL\n"

sigjmp_buf recover_env;
void should_assert_handler(int signal);

void should_assert_handler(int signal)
{
    (void) signal;
    printf(SUCCESS_MSG);
    siglongjmp(recover_env, 1);
}


#define should_assert(code) do {\
    printf("\nTEST: " #code " should assert");\
    int ret;\
    struct sigaction old = {0};\
    struct sigaction act = {0};\
    act.sa_flags = SA_RESTART;\
    act.sa_handler = &should_assert_handler;\
    ret = sigaction(SIGABRT, &act, &old);\
    if (ret == -1) { \
        perror("tried to register sigaction, but failed");\
        exit(1);\
    }\
    if (sigsetjmp(recover_env, 1) == 0) {\
        code;\
    } else {\
        ret = sigaction(SIGABRT, &old, NULL);\
        if (ret == -1) { \
            perror("tried to restore sigaction, but failed");\
            exit(1);\
        }\
        break;\
    }\
    printf(FAILURE_MSG);\
} while (0)

#define should_equal(code1, code2) do {\
    printf("\nTEST: " #code1 " should == " #code2);\
    if ((code1) == (code2)) {\
        printf(SUCCESS_MSG);\
    } else {\
        printf(FAILURE_MSG);\
    }\
} while(0)

#define should_approximate(code1, code2, epsilon) do {\
    printf("\nTEST: " #code1 " should == " #code2);\
    int is_above_lower_bound = (code1) > ((code2) - (epsilon));\
    int is_below_upper_bound = (code1) < ((code2) + (epsilon));\
    if (is_above_lower_bound && is_below_upper_bound) {\
        printf(SUCCESS_MSG);\
    } else {\
        printf(FAILURE_MSG);\
    }\
} while(0)

#define should_true(code) do {\
    printf("\nTEST: " #code " should be true");\
    if ((code)) {\
        printf(SUCCESS_MSG);\
    } else {\
        printf(FAILURE_MSG);\
    }\
} while(0);
#endif //TESTING_H
