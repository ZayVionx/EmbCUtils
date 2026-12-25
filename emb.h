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

#ifndef __EMB_H__
#define __EMB_H__

/*============================ INCLUDES ======================================*/
#include "emb_common.h"

#ifdef   __cplusplus
extern "C" {
#endif
/*============================ MACROS ========================================*/

/**
 * \addtogroup gBasic 1 Basic
 * @{
 */
#define __EMB_VERSION_MAJOR__           1
#define __EMB_VERSION_MINOR__           0
#define __EMB_VERSION_PATCH__           0
#define __EMB_VERSION_EXTRA__           ""

#define __EMB_VERSION__         ( __EMB_VERSION_MAJOR__ * 10000ul               \
                                + __EMB_VERSION_MINOR__ * 100ul                 \
                                + __EMB_VERSION_PATCH__ )

#define __EMB_VERSION_STR__                                                     \
                "EmbEssentials version: "                                       \
                EMB_STRING(                                                     \
                    EMB_CONNECT5( __EMB_VERSION_MAJOR__, .,                     \
                                  __EMB_VERSION_MINOR__, .,                     \
                                  __EMB_VERSION_PATCH__ ))__EMB_VERSION_EXTRA__

/** @} */

/*============================ MACROFIED FUNCTIONS ===========================*/
/*============================ TYPES =========================================*/
/*============================ GLOBAL VARIABLES ==============================*/
/*============================ LOCAL VARIABLES ===============================*/
/*============================ PROTOTYPES ====================================*/
/*============================ IMPLEMENTATION ================================*/
/*============================ END ===========================================*/
#ifdef   __cplusplus
}
#endif
#endif /* __EMB_H__ */
