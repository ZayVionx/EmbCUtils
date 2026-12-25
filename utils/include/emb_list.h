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

#ifndef __EMB_LIST_H__
#define __EMB_LIST_H__

/*============================ INCLUDES ======================================*/
#include <stddef.h>
#include "emb_common.h"

#ifdef   __cplusplus
extern "C" {
#endif
/*============================ MACROS ========================================*/
/*============================ MACROFIED FUNCTIONS ===========================*/
/*! @brief 
 *
 */
#define emb_list_entry(ptr, type, member)                                       \
                ((type *)((char *)(ptr) - offsetof(type, member)))

/*============================ TYPES =========================================*/
typedef struct emb_list_t {
    struct emb_list_t *prev;
    struct emb_list_t *next;
} emb_list_t;

/*============================ GLOBAL VARIABLES ==============================*/
/*============================ LOCAL VARIABLES ===============================*/
/*============================ PROTOTYPES ====================================*/

EMB_STATIC_INLINE
void emb_list_init(emb_list_t *ptList)
{
    emb_assert(ptList != NULL);
    ptList->prev = ptList;
    ptList->next = ptList;
}

EMB_STATIC_INLINE
void emb_list_add_head(emb_list_t *ptHead, emb_list_t *ptNode)
{
    emb_assert(ptHead != NULL);
    emb_assert(ptNode != NULL);
    ptNode->next       = ptHead->next;
    ptNode->prev       = ptHead;
    ptHead->next->prev = ptNode;
    ptHead->next       = ptNode;
}

EMB_STATIC_INLINE
void emb_list_add_tail(emb_list_t *ptHead, emb_list_t *ptNode)
{
    emb_assert(ptHead != NULL);
    emb_assert(ptNode != NULL);
    ptNode->next       = ptHead;
    ptNode->prev       = ptHead->prev;
    ptHead->prev->next = ptNode;
    ptHead->prev       = ptNode;
}

EMB_STATIC_INLINE
void emb_list_del_node(emb_list_t *ptNode)
{
    emb_assert(ptNode != NULL);
    ptNode->prev->next = ptNode->next;
    ptNode->next->prev = ptNode->prev;
    ptNode->prev       = ptNode;
    ptNode->next       = ptNode;
}

EMB_STATIC_INLINE
void emb_list_move_head(emb_list_t *ptHead, emb_list_t *ptNode)
{
    emb_assert(ptHead != NULL);
    emb_assert(ptNode != NULL);
    emb_list_del_node(ptNode);
    emb_list_add_head(ptHead, ptNode);
}

EMB_STATIC_INLINE
void emb_list_move_tail(emb_list_t *ptHead, emb_list_t *ptNode)
{
    emb_assert(ptHead != NULL);
    emb_assert(ptNode != NULL);
    emb_list_del_node(ptNode);
    emb_list_add_tail(ptHead, ptNode);
}

/*============================ IMPLEMENTATION ================================*/
/*============================ END ===========================================*/
#ifdef   __cplusplus
}
#endif
#endif /* __EMB_LIST_H__ */
