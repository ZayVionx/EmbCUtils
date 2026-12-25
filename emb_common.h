/****************************************************************************
*  Copyright 2026 ZJY <Email:zhujinyuan818@gmail.com>                       *
*                                                                           *
*  Licensed under the Apache License, Version 2.0 (the "License");          *
*  you may not use this file except in compliance with the License.         *
*  You may obtain a copy of the License at                                  *
*                                                                           *
*     http://www.apache.org/licenses/LICENSE-2.0                            *
*                                                                           *
*
*  Unless required by applicable law or agreed to in writing, software      *
*  distributed under the License is distributed on an "AS IS" BASIS,        *
*  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. *
*  See the License for the specific language governing permissions and      *
*  limitations under the License.                                           *
*                                                                           *
****************************************************************************/

#ifndef __EMB_COMMON_H__
#define __EMB_COMMON_H__

/*============================ INCLUDES ======================================*/
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include "emb_arch_port.h"

#ifdef   __cplusplus
extern "C" {
#endif
/*============================ MACROS ========================================*/
/*============================ MACROFIED FUNCTIONS ===========================*/

#ifndef EMB_UNUSED
#   define EMB_UNUSED(x)            (void)(x)
#endif

#ifndef EMB_MIN
#   define EMB_MIN(a, b)            ((a) <= (b) ? (a) : (b))
#endif

#ifndef EMB_MAX
#   define EMB_MAX(a, b)            ((a) >= (b) ? (a) : (b))
#endif

#ifndef dimof
#   define dimof(array)             (sizeof(array) / sizeof(array[0]))
#endif

#define __EMB_STRING(x)             #x
#define EMB_STRING(x)               __EMB_STRING(x)


#if defined(__EMB_CONFIG_ASSERT_ENABLE__) && __EMB_CONFIG_ASSERT_ENABLE__
/*! \brief Check a condition at runtime
 *  \param[in] expr The condition to check. 
                    A nonzero value passes the assertion.
 * 
 *  \note On failure, the macro logs the file name, line number, 
 *        and failed expression. It then invokes \c EMB_BREAKPOINT 
 *        before entering an infinite loop.
 */
#define emb_assert(expr)                                                        \
                do {                                                            \
                    if ((expr)) { break; }                                      \
                    const char *slash = strrchr(__FILE__, '/');                 \
                    if (!slash){slash = strrchr(__FILE__, '\\');}               \
                                                                                \
                    __EMB_PRINTF__(                                             \
                        "%s\r\n========== ASSERT ==========\r\n"                \
                        "[FILE] %s(%d)\r\n"                                     \
                        "[FAIL] %s"                                             \
                        "\r\n============================\r\n%s",               \
                        __EMB_CONFIG_ANSI_COLOR_ENABLE__ ? "\x1b[1;31m" : "",   \
                        slash ? slash + 1 : __FILE__, __LINE__, #expr,          \
                        __EMB_CONFIG_ANSI_COLOR_ENABLE__ ? "\x1b[0m" : ""       \
                    );                                                          \
                    EMB_BREAKPOINT;                                             \
                    while (1) { }                                               \
                } while(0)
#else
#define emb_assert(expr)            ((void)0)
#endif



#if defined(__EMB_CONFIG_LOG_ENABLE__) && __EMB_CONFIG_LOG_ENABLE__
/*!
 * \note do NOT use this macro directly
 */
#define __emb_log_printf(__COLOR, __LEVEL, __FMT, ...)                          \
                    __EMB_PRINTF__(                                             \
                        __EMB_CONFIG_ANSI_COLOR_ENABLE__                        \
                        ? __COLOR "[" __LEVEL "] " __FMT "\x1b[0m\r\n"          \
                        :         "[" __LEVEL "] " __FMT "\r\n",                \
                        ##__VA_ARGS__                                           \
                    )

/*! \brief Write a formatted log message at the INFO, WARN, or ERROR level.
 *  \param[in] fmt, ... Format string literal and optional arguments.
 *
 *  \note Each log message starts with its level and ends with CRLF.
 *        Colored output is enabled when \c __EMB_CONFIG_ANSI_COLOR_ENABLE__ is 1.
 */
#define emb_log_info(fmt, ...)                                                  \
                        __emb_log_printf("\x1b[1;32m", "INFO",  fmt, __VA_ARGS__)
#define emb_log_warn(fmt, ...)                                                  \
                        __emb_log_printf("\x1b[1;33m", "WARN",  fmt, __VA_ARGS__)
#define emb_log_error(fmt, ...)                                                 \
                        __emb_log_printf("\x1b[1;31m", "ERROR", fmt, __VA_ARGS__)
#else
#define emb_log_info(...)           ((void)0)
#define emb_log_warn(...)           ((void)0)
#define emb_log_error(...)          ((void)0)
#endif


/*----------------------------------------------------------------------------*
 * Helpers                                                                    *
 *----------------------------------------------------------------------------*/
#undef _

#undef __EMB_CONNECT2
#undef __EMB_CONNECT3
#undef __EMB_CONNECT4
#undef __EMB_CONNECT5
#undef __EMB_CONNECT6
#undef __EMB_CONNECT7
#undef __EMB_CONNECT8
#undef __EMB_CONNECT9

#undef EMB_CONNECT2
#undef EMB_CONNECT3
#undef EMB_CONNECT4
#undef EMB_CONNECT5
#undef EMB_CONNECT6
#undef EMB_CONNECT7
#undef EMB_CONNECT8
#undef EMB_CONNECT9

#undef EMB_CONNECT

#undef __MACRO_EXPANDING
#define __MACRO_EXPANDING(...)                          __VA_ARGS__

/*!
 * \note do NOT use this macro directly
 */
#ifndef __EMB_VA_NUM_ARGS_IMPL
#   define __EMB_VA_NUM_ARGS_IMPL( _0,_1,_2,_3,_4,_5,_6,_7,_8,_9,_10,_11,       \
                                   _12,_13,_14,_15,_16,_N, ...)     _N
#endif

/*!
 * \brief A macro to count the number of parameters
 * 
 * \note if GNU extension is not supported or enabled, the following express will
 *       be false:  (__EMB_VA_NUM_ARGS() != 0)
 *       This might cause problems when in this library.
 */
#ifndef __EMB_VA_NUM_ARGS
#define __EMB_VA_NUM_ARGS(...)                                                  \
            __EMB_VA_NUM_ARGS_IMPL( 0, ##__VA_ARGS__,16,15,14,13,12,11,10,9,    \
                                    8,7,6,5,4,3,2,1,0)
#endif

#define __EMB_CONNECT2(__A, __B)                        __A##__B
#define __EMB_CONNECT3(__A, __B, __C)                   __A##__B##__C
#define __EMB_CONNECT4(__A, __B, __C, __D)              __A##__B##__C##__D
#define __EMB_CONNECT5(__A, __B, __C, __D, __E)                                 \
                                    __A##__B##__C##__D##__E
#define __EMB_CONNECT6(__A, __B, __C, __D, __E, __F)                            \
                                    __A##__B##__C##__D##__E##__F
#define __EMB_CONNECT7(__A, __B, __C, __D, __E, __F, __G)                       \
                                    __A##__B##__C##__D##__E##__F##__G
#define __EMB_CONNECT8(__A, __B, __C, __D, __E, __F, __G, __H)                  \
                                    __A##__B##__C##__D##__E##__F##__G##__H
#define __EMB_CONNECT9(__A, __B, __C, __D, __E, __F, __G, __H, __I)             \
                                    __A##__B##__C##__D##__E##__F##__G##__H##__I

#define EMB_CONNECT2(__A, __B)              __EMB_CONNECT2(__A, __B)
#define EMB_CONNECT3(__A, __B, __C)         __EMB_CONNECT3(__A, __B, __C)
#define EMB_CONNECT4(__A, __B, __C, __D)                                        \
                __EMB_CONNECT4(__A, __B, __C, __D)
#define EMB_CONNECT5(__A, __B, __C, __D, __E)                                   \
                __EMB_CONNECT5(__A, __B, __C, __D, __E)
#define EMB_CONNECT6(__A, __B, __C, __D, __E, __F)                              \
                __EMB_CONNECT6(__A, __B, __C, __D, __E, __F)
#define EMB_CONNECT7(__A, __B, __C, __D, __E, __F, __G)                         \
                __EMB_CONNECT7(__A, __B, __C, __D, __E, __F, __G)
#define EMB_CONNECT8(__A, __B, __C, __D, __E, __F, __G, __H)                    \
                __EMB_CONNECT8(__A, __B, __C, __D, __E, __F, __G, __H)
#define EMB_CONNECT9(__A, __B, __C, __D, __E, __F, __G, __H, __I)               \
                __EMB_CONNECT9(__A, __B, __C, __D, __E, __F, __G, __H, __I)

#define EMB_CONNECT(...)                                                        \
            EMB_CONNECT2( EMB_CONNECT,                                          \
                          __EMB_VA_NUM_ARGS(__VA_ARGS__))(__VA_ARGS__)

#define EMB_SAFE_NAME(__name)       EMB_CONNECT(__,__name,__LINE__)


#undef __emb_using1
#undef __emb_using2
#undef __emb_using3
#undef __emb_using4
#undef emb_using

#define __emb_using1(__declare)                                                 \
            for (__declare,                                                     \
                *EMB_CONNECT3(__emb_using_, __LINE__,_ptr) = NULL;              \
                 EMB_CONNECT3(__emb_using_, __LINE__,_ptr)++ == NULL;           \
                )

#define __emb_using2(__declare, __on_leave_expr)                                \
            for (__declare,                                                     \
                *EMB_CONNECT3(__emb_using_, __LINE__,_ptr) = NULL;              \
                 EMB_CONNECT3(__emb_using_, __LINE__,_ptr)++ == NULL;           \
                 (__on_leave_expr)                                              \
                )

#define __emb_using3(__declare, __on_enter_expr, __on_leave_expr)               \
            for (__declare,                                                     \
                *EMB_CONNECT3(__emb_using_, __LINE__,_ptr) = NULL;              \
                 EMB_CONNECT3(__emb_using_, __LINE__,_ptr)++ == NULL ?          \
                    ((__on_enter_expr),1) : 0;                                  \
                 (__on_leave_expr)                                              \
                )

#define __emb_using4(__declare1, __declare2, __on_enter_expr, __on_leave_expr)  \
            for (__declare1,                                                    \
                 __declare2,                                                    \
                *EMB_CONNECT3(__emb_using_, __LINE__,_ptr) = NULL;              \
                 EMB_CONNECT3(__emb_using_, __LINE__,_ptr)++ == NULL ?          \
                    ((__on_enter_expr),1) : 0;                                  \
                 (__on_leave_expr)                                              \
                )

#define emb_using(...)                                                          \
                EMB_CONNECT2(   __emb_using,                                    \
                                __EMB_VA_NUM_ARGS(__VA_ARGS__))                 \
                                    (__VA_ARGS__)


#undef __emb_with1
#undef __emb_with2
#undef __emb_with3
#undef emb_with

#define __emb_with1(__addr)                                                     \
            emb_using(__typeof__(*__addr) *_=(__addr))

#define __emb_with2(__type, __addr)                                             \
            emb_using(__type *_=(__addr))

#define __emb_with3(__type, __addr, __item)                                     \
            emb_using(__type *_=(__addr), *__item = _, _=_, _=_)

#define emb_with(...)                                                           \
            EMB_CONNECT2(   __emb_with,                                         \
                            __EMB_VA_NUM_ARGS(__VA_ARGS__))                     \
                                (__VA_ARGS__)


#undef __emb_foreach1
#undef __emb_foreach2
#undef __emb_foreach3
#undef emb_foreach

#define __emb_foreach1(__array)                                                 \
            emb_using(__typeof__(__array[0]) *_ = __array)                      \
            for (   uint_fast32_t EMB_SAFE_NAME(count) = dimof(__array);        \
                    EMB_SAFE_NAME(count) > 0;                                   \
                    _++, EMB_SAFE_NAME(count)--                                 \
                )

#define __emb_foreach2(__type, __array)                                         \
            emb_using(__type *_ = __array)                                      \
            for (   uint_fast32_t EMB_SAFE_NAME(count) = dimof(__array);        \
                    EMB_SAFE_NAME(count) > 0;                                   \
                    _++, EMB_SAFE_NAME(count)--                                 \
                )

#define __emb_foreach3(__type, __array, __item)                                 \
            emb_using(__type *_ = __array, *__item = _, _=_, _=_)               \
            for (   uint_fast32_t EMB_SAFE_NAME(count) = dimof(__array);        \
                    EMB_SAFE_NAME(count) > 0;                                   \
                    _++, __item = _, EMB_SAFE_NAME(count)--                     \
                )

#define emb_foreach(...)                                                        \
            EMB_CONNECT2(   __emb_foreach,                                      \
                            __EMB_VA_NUM_ARGS(__VA_ARGS__))                     \
                                (__VA_ARGS__)

/*============================ TYPES =========================================*/
/*============================ GLOBAL VARIABLES ==============================*/
/*============================ LOCAL VARIABLES ===============================*/
/*============================ PROTOTYPES ====================================*/
/*============================ IMPLEMENTATION ================================*/
/*============================ END ===========================================*/
#ifdef   __cplusplus
}
#endif
#endif /* __EMB_COMMON_H__ */
