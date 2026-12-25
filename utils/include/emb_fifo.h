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

#ifndef __EMB_FIFO_H__
#define __EMB_FIFO_H__

/*============================ INCLUDES ======================================*/
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "emb_common.h"

#ifdef   __cplusplus
extern "C" {
#endif
/*============================ MACROS ========================================*/
/*============================ MACROFIED FUNCTIONS ===========================*/

/**
 * @defgroup EMB_FIFO FIFO
 * @brief Fixed-size element FIFO with caller-provided storage.
 *
 * The FIFO supports arbitrary nonzero capacities and uses all slots.
 * Counts and capacities are expressed in elements, not bytes.
 * Writes never overwrite unread elements.
 *
 * @par Buffer requirements
 *          - All pointer arguments must be non-NULL, 
 *            even for zero-length transfers.
 *          - Transfer buffers must not overlap the FIFO storage.
 *          - With assertions disabled, transfers return false or zero for NULL
 *            arguments. State queries require a valid FIFO instance.
 *
 * @par Concurrency
 *          - Producer: emb_fifo_put(), emb_fifo_in().
 *          - Consumer: emb_fifo_get(), emb_fifo_out(), emb_fifo_peek(),
 *            emb_fifo_skip().
 *          - Operations on the same side require external serialization.
 *          - State queries return independent snapshots.
 *          - Initialization and reset require exclusive access.
 *
 * @warning SPSC concurrency requires `__EMB_CONFIG_CRITICAL_ENABLE__ = 1`
 *          and platform critical sections that provide mutual exclusion
 *          and memory ordering. Otherwise, serialize all access externally.
 *
 * @{
 */

/*============================ TYPES =========================================*/

/**
 * @brief FIFO configuration.
 * Initialization copies the configuration, not the storage.
 * @pre Must keep at least `wElemBytes * wFifoDepth` writable bytes available 
 *      for the FIFO's lifetime. The FIFO cannot check the buffer size.
 */
typedef struct {
    uint8_t       *pchBuffer;   //!< Base address of the FIFO storage.
    uint32_t       wElemBytes;  //!< Element size in bytes. Must be nonzero.
    uint32_t       wFifoDepth;  //!< FIFO capacity in elements. Must be nonzero.
} emb_fifo_cfg_t;


/**
 * @brief FIFO instance. Call emb_fifo_init() before use.
 * @warning Do not modify members directly or copy an active instance.
 *          Copies share the same storage but track separate positions.
 */
typedef struct {
    emb_fifo_cfg_t tCFG;        //!< Active FIFO configuration.
          uint32_t wOccupancy;  //!< Number of committed, unread elements.
          uint32_t wWriteIndex; //!< Index of the next slot to write.
          uint32_t wReadIndex;  //!< Index of the next slot to read.
} emb_fifo_t;

/*============================ GLOBAL VARIABLES ==============================*/
/*============================ LOCAL VARIABLES ===============================*/
/*============================ PROTOTYPES ====================================*/
/**
 * @brief Initialize an empty FIFO without clearing its storage.
 * @param[out] ptThis FIFO instance.
 * @param[in]  ptCFG  FIFO configuration.
 * @return true on success, or false if an argument is invalid or the
 *         required storage size exceeds `SIZE_MAX`.
 * 
 * @pre  Requires exclusive access.
 * @note When assertions are enabled, NULL pointers and zero dimensions
 *       trigger an assertion. On a false return, the instance is unchanged.
 */
extern
bool emb_fifo_init(emb_fifo_t *ptThis, const emb_fifo_cfg_t *ptCFG);

/**
 * @brief Append one element to the FIFO.
 * @param[in,out] ptThis   FIFO instance.
 * @param[in]     pvSource Element to copy (`wElemBytes` bytes).
 * @return true on success, or false if the FIFO is full.
 */
extern
bool emb_fifo_put(emb_fifo_t *ptThis, const void *pvSource);

/**
 * @brief Read and remove the oldest element.
 * @param[in,out] ptThis        FIFO instance.
 * @param[out]    pvDestination Buffer of at least `wElemBytes` bytes.
 * @return true on success, or false if the FIFO is empty.
 * @note On failure, the destination remains unchanged.
 */
extern
bool emb_fifo_get(emb_fifo_t *ptThis, void *pvDestination);

/**
 * @brief Read the oldest element without removing it.
 * @param[in]  ptThis        FIFO instance.
 * @param[out] pvDestination Buffer of at least `wElemBytes` bytes.
 * @return true on success, or false if the FIFO is empty.
 * @note On failure, the destination remains unchanged.
 */
extern
bool emb_fifo_peek(const emb_fifo_t *ptThis, void *pvDestination);

/**
 * @brief Append up to `tElemCount` elements in source order.
 * @param[in,out] ptThis     FIFO instance.
 * @param[in]     pvSource   Non-NULL buffer with at least `tElemCount` elements.
 * @param[in]     tElemCount Number of elements requested.
 * @return Number written, limited by the available space. Returns zero
 *         if the FIFO is full or `tElemCount` is zero.
 */
extern
size_t emb_fifo_in(emb_fifo_t *ptThis, const void *pvSource, size_t tElemCount);

/**
 * @brief Read and remove up to `tElemCount` elements, oldest first.
 * @param[in,out] ptThis        FIFO instance.
 * @param[out]    pvDestination Non-NULL buffer for at least `tElemCount` elements.
 * @param[in]     tElemCount    Number of elements requested.
 * @return Number read, or zero if the FIFO is empty or `tElemCount` is zero.
 * @note Bytes beyond the transferred elements remain unchanged.
 */
extern
size_t emb_fifo_out(emb_fifo_t *ptThis, void *pvDestination, size_t tElemCount);

/**
 * @brief Discard up to `tElemCount` elements, oldest first.
 * @param[in,out] ptThis     FIFO instance.
 * @param[in]     tElemCount Maximum number of elements to discard.
 * @return Number discarded, or zero if the FIFO is empty or `tElemCount` is zero.
 * @note The function neither copies nor clears the discarded elements.
 */
extern
size_t emb_fifo_skip(emb_fifo_t *ptThis, size_t tElemCount);

/**
 * @brief Discard all elements but retain the configuration and stored bytes.
 * @param[in,out] ptThis FIFO instance.
 * @warning Requires exclusive access.
 */
extern
void emb_fifo_reset(emb_fifo_t *ptThis);


/*============================ IMPLEMENTATION ================================*/

/*! @brief Return the current number of unread elements. 
 */
EMB_STATIC_INLINE
size_t emb_fifo_len(const emb_fifo_t *ptThis)
{
    emb_assert(ptThis != NULL);

    uint32_t wOccupancy;
    emb_critical_state_t tState;

    EMB_ENTER_CRITICAL(tState);
    wOccupancy = ptThis->wOccupancy;
    EMB_EXIT_CRITICAL(tState);

    return wOccupancy;
}

/*! @brief Return the FIFO capacity in elements. 
 */
EMB_STATIC_INLINE
size_t emb_fifo_size(const emb_fifo_t *ptThis)
{
    emb_assert(ptThis != NULL);
    return ptThis->tCFG.wFifoDepth;
}

/*! @brief Return the number of free slots.  
 */
EMB_STATIC_INLINE
size_t emb_fifo_avail(const emb_fifo_t *ptThis)
{
    const size_t tOccupancy = emb_fifo_len(ptThis);
    return ptThis->tCFG.wFifoDepth - tOccupancy;
}

/*! @brief Return true if the FIFO is empty. 
 */
EMB_STATIC_INLINE
bool emb_fifo_is_empty(const emb_fifo_t *ptThis)
{
    return (emb_fifo_len(ptThis) == 0U);
}

/*! @brief Return true if the FIFO is full. 
 */
EMB_STATIC_INLINE
bool emb_fifo_is_full(const emb_fifo_t *ptThis)
{
    const size_t tOccupancy = emb_fifo_len(ptThis);
    return (tOccupancy == ptThis->tCFG.wFifoDepth);
}


/** @} */  /* EMB_FIFO */

/*============================ END ===========================================*/
#ifdef   __cplusplus
}
#endif
#endif /* __EMB_FIFO_H__ */
