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

#ifndef __EMB_CONFIG_H__
#define __EMB_CONFIG_H__

/*============================ INCLUDES ======================================*/

#ifdef   __cplusplus
extern "C" {
#endif
/*============================ MACROS ========================================*/

//*** <<< Use Configuration Wizard in Context Menu >>> ***

// <h> 1. Debug Configuration
// <i> System services (Assert, Log, etc.)

    // <q> Enable ANSI Colors
    // <i> Decorates logs with VT100 color codes.
    #ifndef __EMB_CONFIG_ANSI_COLOR_ENABLE__
    #   define __EMB_CONFIG_ANSI_COLOR_ENABLE__             1
    #endif

    // <h> Assertion Service
    // <i> Design-by-Contract enforcement settings.

        // <q> Enable Runtime Assertions
        // <i> Master switch for EMB_ASSERT().
        #ifndef __EMB_CONFIG_ASSERT_ENABLE__
        #   define __EMB_CONFIG_ASSERT_ENABLE__             1
        #endif
    // </h>

    // <h> Logging Service
    // <i> System-wide diagnostic output settings.

        // <q> Enable Global Logging
        // <i> Master switch to compile-in logging logic.
        #ifndef __EMB_CONFIG_LOG_ENABLE__
        #   define __EMB_CONFIG_LOG_ENABLE__                1
        #endif
    // </h>

    // <h> Critical Section Service

        // <q> Enable Critical Section Protection
        // <i> Enable platform-specific synchronization for shared resources.
        // <i> Disable only when concurrent access is externally serialized
        // <i> or when the application runs in a single execution context.
        #ifndef __EMB_CONFIG_CRITICAL_ENABLE__
        #   define __EMB_CONFIG_CRITICAL_ENABLE__           0
        #endif
    // </h>
// </h>

// <h> 2. Component Configuration
// <i> Hardware abstraction and device driver settings.

    // <h> Button Subsystem (EMB_BTN)
    // <i> Time reference.
    
        // <o> Scanning Period (ms) <1-20>
        // <i> The physical interval at which emb_btn_scan() is invoked.
        // <i> CRITICAL: This defines the time-base for all temporal filters.
        #ifndef __EMB_CONFIG_BTN_SCAN_PERIOD_MS__
        #   define __EMB_CONFIG_BTN_SCAN_PERIOD_MS__        1U
        #       if (__EMB_CONFIG_BTN_SCAN_PERIOD_MS__ == 0U || __EMB_CONFIG_BTN_SCAN_PERIOD_MS__ > 20U)
        #       error "__EMB_CONFIG_BTN_SCAN_PERIOD_MS__ must be within [1, 20] ms."
        #       endif
        #endif

        // <h> Temporal Filter Defaults
        // <i> Baseline timing parameters for button instances.

            // <o> Debounce Threshold (ms) <10-50>
            // <i> Low-pass filter constant for mechanical contact bounce.
            #ifndef __EMB_CONFIG_BTN_DEFAULT_DEBOUNCE_MS__
            #   define __EMB_CONFIG_BTN_DEFAULT_DEBOUNCE_MS__           20U
            #endif

            // <o> Click Window (ms) <20-1000>
            // <i> The maximum interval time determined as a click.
            #ifndef __EMB_CONFIG_BTN_DEFAULT_CLICK_MS__
            #   define __EMB_CONFIG_BTN_DEFAULT_CLICK_MS__              30U
            #endif

            // <o> Double-Click Window (ms) <20-1000>
            // <i> Max inter-arrival time to register a double-click.
            #ifndef __EMB_CONFIG_BTN_DEFAULT_DOUBLE_CLICK_MS__
            #   define __EMB_CONFIG_BTN_DEFAULT_DOUBLE_CLICK_MS__       50U
            #endif

            // <o> Long-Press Threshold (ms) <100-5000>
            // <i> Hold duration to trigger LONG_PRESS event.
            #ifndef __EMB_CONFIG_BTN_DEFAULT_LONG_PRESS_MS__
            #   define __EMB_CONFIG_BTN_DEFAULT_LONG_PRESS_MS__         1000U
            #endif

            // <o> Long-Press Repeat Threshold (ms) <10-2000>
            // <i> Interval for repeat events while held.
            #ifndef __EMB_CONFIG_BTN_DEFAULT_LONG_PRESS_REPEAT_MS__
            #   define __EMB_CONFIG_BTN_DEFAULT_LONG_PRESS_REPEAT_MS__  500U
            #endif
        // </h>
    // </h>

// </h>

//*** <<< end of configuration section >>> ***

/*============================ MACROFIED FUNCTIONS ===========================*/
/**
 * @brief Platform-specific critical section protection.
 *
 * When enabled, the application must provide:
 *   - EMB_CRITICAL_STATE_TYPE
 *   - EMB_ENTER_CRITICAL(state)
 *   - EMB_EXIT_CRITICAL(state)
 *
 * @note The implementation must provide mutual exclusion and
 *       appropriate memory ordering between participating contexts.
 *
 * @note The exit operation must restore the synchronization state
 *       saved by the corresponding entry operation.
 */
#if (__EMB_CONFIG_CRITICAL_ENABLE__ == 1)

#   ifndef EMB_CRITICAL_STATE_TYPE
#       error "Please define EMB_CRITICAL_STATE_TYPE."
#   endif

#   ifndef EMB_ENTER_CRITICAL
#       error "Please implement EMB_ENTER_CRITICAL(state)."
#   endif

#   ifndef EMB_EXIT_CRITICAL
#       error "Please implement EMB_EXIT_CRITICAL(state)."
#   endif

    typedef EMB_CRITICAL_STATE_TYPE emb_critical_state_t;

#elif (__EMB_CONFIG_CRITICAL_ENABLE__ == 0)

#   if defined(EMB_ENTER_CRITICAL) || defined(EMB_EXIT_CRITICAL) ||             \
       defined(EMB_CRITICAL_STATE_TYPE)
#       error "Enable critical section protection or remove the port definitions."
#   endif

    typedef unsigned int emb_critical_state_t;

#   define EMB_ENTER_CRITICAL(__STATE)                                          \
        do {                                                                    \
            (__STATE) = 0U;                                                     \
        } while (0)

#   define EMB_EXIT_CRITICAL(__STATE)                                           \
        do {                                                                    \
            (void)(__STATE);                                                    \
        } while (0)

#else
#   error "__EMB_CONFIG_CRITICAL_ENABLE__ must be either 0 or 1."
#endif


/**
 * @brief The low level entry for printf.
 * @note  You can define this macro for retargeting.
 */
#ifndef __EMB_PRINTF__
#   if (__EMB_CONFIG_LOG_ENABLE__)
#       include <stdio.h>
#       define __EMB_PRINTF__(fmt, ...) printf((fmt), ##__VA_ARGS__)
#   else
#       define __EMB_PRINTF__(fmt, ...) ((void)0)
#   endif
#endif


#if 0
/**
 * @brief  Custom type alignment query for unsupported compilers.
 *
 * @param  type  The type whose alignment is queried.
 * @return The alignment requirement of the specified type, in bytes.
 *
 * @note   This macro is required only when the compiler port does not
 *         provide a built-in implementation of EMB_ALIGNOF.
 *
 *         To enable this fallback, change the enclosing #if 0 to #if 1
 *         and replace the example expression (__alignof__(type)) with 
 *         the appropriate compiler-specific alignment operator.
 */
#ifndef EMB_PORT_ALIGNOF
#   define EMB_PORT_ALIGNOF(type)       __alignof__(type)
#endif
#endif

/*============================ TYPES =========================================*/
/*============================ GLOBAL VARIABLES ==============================*/
/*============================ LOCAL VARIABLES ===============================*/
/*============================ PROTOTYPES ====================================*/
/*============================ IMPLEMENTATION ================================*/
/*============================ END ===========================================*/
#ifdef   __cplusplus
}
#endif
#endif /* __EMB_CONFIG_H__ */
