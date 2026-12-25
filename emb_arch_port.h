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

#ifndef __EMB_ARCH_PORT_H__
#define __EMB_ARCH_PORT_H__

/*============================ INCLUDES ======================================*/
#include <stdint.h>
#include "emb_config.h"

#ifdef   __cplusplus
extern "C" {
#endif
/*============================ MACROS ========================================*/

/*----------------------------------------------------------------------------*
 * Environment Detection                                                      *
 *----------------------------------------------------------------------------*/
/* for IAR */
#if defined(__IAR_SYSTEMS_ICC__)
#   undef __IS_COMPILER_IAR__
#   define __IS_COMPILER_IAR__                  1

/* TI Arm Compiler (armcl) */
#elif defined(__TI_ARM__)
#   undef __IS_COMPILER_TI_ARM__
#   define __IS_COMPILER_TI_ARM__               1

/* TASKING Compiler */
#elif defined(__TASKING__)
#   undef __IS_COMPILER_TASKING__
#   define __IS_COMPILER_TASKING__              1

/* COSMIC Compiler */
#elif defined(__CSMC__)
#   undef __IS_COMPILER_COSMIC__
#   define __IS_COMPILER_COSMIC__               1

/* arm compiler 5 */
#elif defined(__ARMCC_VERSION) &&                                               \
            ((__ARMCC_VERSION >= 5000000) && (__ARMCC_VERSION < 6000000))       
#   undef __IS_COMPILER_ARM_COMPILER_5__
#   define __IS_COMPILER_ARM_COMPILER_5__       1

/* arm compiler 6 */
#elif defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
#   undef __IS_COMPILER_ARM_COMPILER_6__
#   define __IS_COMPILER_ARM_COMPILER_6__       1

/* TI Arm Clang Compiler (tiarmclang) */
#elif defined(__ti__)
#   undef __IS_COMPILER_TI_ARM_CLANG__
#   define __IS_COMPILER_TI_ARM_CLANG__         1

#else

/* for other clang */
#   if defined(__clang__)
#       undef __IS_COMPILER_LLVM__
#       define __IS_COMPILER_LLVM__             1

/* for gcc */
#   elif defined(__GNUC__)
#       undef __IS_COMPILER_GCC__
#       define __IS_COMPILER_GCC__              1
#   endif

#endif


#undef __IS_COMPILER_ARM_COMPILER__
#if defined(__IS_COMPILER_ARM_COMPILER_5__) && __IS_COMPILER_ARM_COMPILER_5__   \
||  defined(__IS_COMPILER_ARM_COMPILER_6__) && __IS_COMPILER_ARM_COMPILER_6__
#   define __IS_COMPILER_ARM_COMPILER__         1
#endif


/*----------------------------------------------------------------------------*
 * Language Standard Detection                                                *
 *----------------------------------------------------------------------------*/
#undef __IS_COMPILER_SUPPORT_C99__
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
#   define __IS_COMPILER_SUPPORT_C99__          1
#endif

#undef __IS_COMPILER_SUPPORT_C11__
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#   define __IS_COMPILER_SUPPORT_C11__          1
#endif

#undef __IS_COMPILER_SUPPORT_C23__
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
#   define __IS_COMPILER_SUPPORT_C23__          1
#endif

#undef __IS_COMPILER_SUPPORT_CPP11__
#if defined(__cplusplus) && __cplusplus >= 201103L
#   define __IS_COMPILER_SUPPORT_CPP11__        1
#endif


/*----------------------------------------------------------------------------*
 * Compiler Diagnostics                                                       *
 *----------------------------------------------------------------------------*/
// #if defined(__clang__)
// #   pragma clang diagnostic push
// #   pragma clang diagnostic ignored "-Wunknown-warning-option"
// #   pragma clang diagnostic ignored "-Wreserved-identifier"
// #   pragma clang diagnostic ignored "-Wtypedef-redefinition"
// #   pragma clang diagnostic ignored "-Wmissing-declarations"
// #   pragma clang diagnostic ignored "-Wempty-body"
// #   pragma clang diagnostic ignored "-Wmicrosoft-anon-tag"
// #   pragma clang diagnostic ignored "-Wmissing-field-initializers"
// #   pragma clang diagnostic ignored "-Wmissing-declarations"
// #   pragma clang diagnostic ignored "-Wmissing-braces"
// #elif defined(__IS_COMPILER_ARM_COMPILER_5__)
// /*! arm compiler 5 */
// #   pragma push
// #   pragma diag_suppress 1,64,174,177,188,68,513,144,2525
// #elif defined(__IS_COMPILER_IAR__)
// /*! IAR */
// #elif defined(__IS_COMPILER_GCC__)
// #   pragma GCC diagnostic push
// #   pragma GCC diagnostic ignored "-Wmissing-declarations"
// #   pragma GCC diagnostic ignored "-Wempty-body"
// #   pragma GCC diagnostic ignored "-Wpragmas"
// #   pragma GCC diagnostic ignored "-Wformat="
// #   pragma GCC diagnostic ignored "-Wmissing-braces"
// #   pragma GCC diagnostic ignored "-Wmissing-declarations"
// #endif


/*----------------------------------------------------------------------------*
 * Language Feature Adaptation                                                *
 *----------------------------------------------------------------------------*/
#if defined(__has_attribute)
#   define EMB_HAS_ATTRIBUTE(x)             __has_attribute(x)
#else
#   define EMB_HAS_ATTRIBUTE(x)             0
#endif

/* Fallthrough Extension */
#if EMB_HAS_ATTRIBUTE(fallthrough)
#   define EMB_FALLTHROUGH_EXTENSION        __attribute__((__fallthrough__)) 
#else
#   define EMB_FALLTHROUGH_EXTENSION        ((void)0)
#endif


/* C23 / C++17 and later */
#if defined(__IS_COMPILER_SUPPORT_C23__) ||                                     \
   (defined(__cplusplus) && __cplusplus >= 201703L) ||                          \
   (defined(_MSVC_LANG)  && _MSVC_LANG >= 201703L)
#   define EMB_STATIC_INLINE                static inline
#   define EMB_ALIGNOF(type)                alignof(type)
#   define EMB_FALLTHROUGH                  [[fallthrough]]

/* C++11 / C++14 */
#elif defined(__IS_COMPILER_SUPPORT_CPP11__) ||                                \
     (defined(_MSVC_LANG) && _MSVC_LANG >= 201103L)
#   define EMB_STATIC_INLINE                static inline
#   define EMB_ALIGNOF(type)                alignof(type)
#   define EMB_FALLTHROUGH                  EMB_FALLTHROUGH_EXTENSION

/* C11 / C17 */
#elif defined(__IS_COMPILER_SUPPORT_C11__)
#   define EMB_STATIC_INLINE                static inline
#   define EMB_ALIGNOF(type)                _Alignof(type)
#   define EMB_FALLTHROUGH                  EMB_FALLTHROUGH_EXTENSION

/* Microsoft Visual C/C++ */
#elif defined(_MSC_VER)
#   define EMB_STATIC_INLINE                static __inline
#   define EMB_ALIGNOF(type)                __alignof(type)
#   define EMB_FALLTHROUGH                  ((void)0)

/* Arm Compiler 5 */
#elif defined(__IS_COMPILER_ARM_COMPILER_5__)
#   define EMB_STATIC_INLINE                static __inline
#   define EMB_ALIGNOF(type)                __alignof__(type)
#   define EMB_FALLTHROUGH                  ((void)0)

/* IAR Arm Compiler */
#elif defined(__IS_COMPILER_IAR__) && defined(__ICCARM__)
#   define EMB_STATIC_INLINE                static inline
#   define EMB_ALIGNOF(type)                __ALIGNOF__(type)
#   define EMB_FALLTHROUGH                  ((void)0)

/* GCC / Clang / ArmClang / TI Arm Clang */
#elif defined(__clang__) || defined(__GNUC__)
#   define EMB_STATIC_INLINE                static inline
#   define EMB_ALIGNOF(type)                __alignof__(type)
#   define EMB_FALLTHROUGH                  EMB_FALLTHROUGH_EXTENSION

/* Other Compilers */
#else
#   define EMB_STATIC_INLINE                static inline
#   define EMB_FALLTHROUGH                  ((void)0)

#   if defined(EMB_PORT_ALIGNOF)
#       define EMB_ALIGNOF(type)            EMB_PORT_ALIGNOF(type)
#   else
#       error "Please configure EMB_PORT_ALIGNOF(type) in emb_config.h "
#   endif
#endif


/*----------------------------------------------------------------------------*
 * Compiler Attributes                                                        *
 *----------------------------------------------------------------------------*/
/* Microsoft Visual C/C++ */
#if defined(_MSC_VER)
#   define EMB_WEAK
#   define EMB_NONNULL(...)
#   define EMB_STATIC_FORCEINLINE           static __forceinline

/* Arm Compiler 5 */
#elif defined(__IS_COMPILER_ARM_COMPILER_5__)
#   define EMB_WEAK                         __attribute__((__weak__))
#   define EMB_NONNULL(...)
#   define EMB_STATIC_FORCEINLINE           static __forceinline

/* IAR Arm Compiler */
#elif defined(__IS_COMPILER_IAR__) && defined(__ICCARM__)
#   define EMB_WEAK                         __weak
#   define EMB_NONNULL(...)
#   define EMB_STATIC_FORCEINLINE           _Pragma("inline=forced") static inline

/* GCC / Clang with ELF */
#elif defined(__ELF__) && (defined(__clang__) || defined(__GNUC__))
#   define EMB_WEAK                         __attribute__((__weak__))
#   define EMB_NONNULL(...)                 __attribute__((__nonnull__(__VA_ARGS__)))
#   define EMB_STATIC_FORCEINLINE           EMB_STATIC_INLINE __attribute__((__always_inline__))

/* GCC / Clang without ELF */
#elif defined(__clang__) || defined(__GNUC__)
#   define EMB_WEAK
#   define EMB_NONNULL(...)
#   define EMB_STATIC_FORCEINLINE           EMB_STATIC_INLINE __attribute__((__always_inline__))

/* Other Compilers */
#else
#   define EMB_WEAK
#   define EMB_NONNULL(...)
#   define EMB_STATIC_FORCEINLINE           EMB_STATIC_INLINE
#endif


/*----------------------------------------------------------------------------*
 * Platform Specific Implementation                                           *
 *----------------------------------------------------------------------------*/
/* Windows - MSVC */
#if defined(_WIN32) && defined(_MSC_VER)
#   include <intrin.h>
#   define EMB_BREAKPOINT                   __debugbreak()

/* Windows - Others */
#elif defined(_WIN32)
#   include <windows.h>
#   define EMB_BREAKPOINT                   DebugBreak()

/* Arm Compiler 5 */
#elif defined(__IS_COMPILER_ARM_COMPILER_5__)
#   define EMB_BREAKPOINT                   __breakpoint(0)

/* IAR Arm Compiler */
#elif defined(__IS_COMPILER_IAR__) && defined(__ICCARM__)
#   define EMB_BREAKPOINT                   __asm volatile ("BKPT 0")

/* ARM Cortex-M */
#elif defined(__ARM_ARCH_PROFILE) && (__ARM_ARCH_PROFILE == 'M') &&             \
     (defined(__clang__) || defined(__GNUC__))
#   define EMB_BREAKPOINT                   do {                                                            \
                                                if ((*(volatile const uint32_t *)0xE000EDF0u & 1u) != 0u) { \
                                                    __asm__ volatile ("bkpt #0");                           \
                                                }                                                           \
                                            } while(0)

/* Other Platforms */
#else
#   define EMB_BREAKPOINT                   ((void)0)
#endif



/*============================ END ===========================================*/
#ifdef   __cplusplus
}
#endif
#endif /* __EMB_ARCH_PORT_H__ */
