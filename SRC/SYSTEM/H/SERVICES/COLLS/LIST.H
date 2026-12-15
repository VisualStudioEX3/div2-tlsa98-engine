//! SYSTEM.DLL - System library for DIV Games Studio 2.
//! @copyright TLSA98 Engine (C) VisualStudioEX3, José Miguel Sánchez Fernández - 2022, 2026
//! @copyright DIV Games Studio 2 (C) Hammer Technologies, Daniel Navarro Medrano - 1998, 1999
/*!
    List container.
*/

#ifndef __SYSTEM_DLL_COLLECTIONS_LIST_H_
#define __SYSTEM_DLL_COLLECTIONS_LIST_H_

#include "../../ENGINE.H"

/// @brief List service id.
#define LIST_SERVICE 1100

/**
 * @brief List container.
 * @remarks A list container where to add or remove items dynamically.
 */
typedef void *list_t;

/**
 * @brief List enumerator.
 * @remarks An enumerator object to iterate each item sequentially.
 * @see list_service_t.getListEnumerator
 * @see list_service_t.readNext
 */
typedef void *list_enumerator_t;

/**
 * @brief List find comparer function predicate.
 * @param value Pointer to the input value to compare.
 * @param args List of values used in comparison.
 * @returns The predicate must return [true] if both values ​​satisfy the comparison, otherwise, [false].
 * @see list_service_t.find
 */
typedef bool (*list_find_item_comparer_f)(const void *, va_list);

typedef list_t *(*list_create_f)(void);
typedef void (*list_destroy_f)(const list_t *);
typedef void (*list_clear_f)(const list_t *);
typedef int (*list_get_count_f)(const list_t *);
typedef bool (*list_is_empty_f)(const list_t *);
typedef void (*list_add_item_f)(list_t *, void *);
typedef void (*list_insert_item_f)(list_t *, const int, void *);
typedef void (*list_remove_item_f)(list_t *, void *);
typedef void (*list_remove_item_at_f)(list_t *, const int);
typedef void *(*list_get_item_f)(const list_t *, const int);
typedef void (*list_set_item_f)(const list_t *, const int, void *);
typedef int (*list_get_item_index_f)(const list_t *, const void *);
typedef void *(*list_find_item_f)(const list_t *, const void *, const list_find_item_comparer_f, ...);
typedef void *(*list_find_item_args_f)(const list_t *, const void *, const list_find_item_comparer_f, va_list);
typedef list_enumerator_t *(*list_get_enumerator_f)(const list_t *);
typedef bool (*list_read_next_item_f)(list_enumerator_t, void **);

/// @brief List service.
typedef struct
{
    /**
     * @brief Creates a new list.
     * @return Returns a pointer to the new list created.
     * @exception LIST_CREATION_FAILED Error allocating memory for list.
     */
    const list_create_f create;

    /**
     * @brief Destroys a list.
     * @param list Pointer to the list to destroy.
     * @remarks Clears the content and free the memory allocated por the list.
     * @exception NULL_LIST_POINTER The list pointer is [NULL].
     */
    const list_destroy_f destroy;

    /**
     * @brief Clears the conrtent of a list.
     * @param list Pointer to the list to clear.
     * @remarks This function remove all items but not release the list. Use [clearList] method to release the list and their memory allocated.
     * @exception NULL_LIST_POINTER The list pointer is [NULL].
     */
    const list_clear_f clear;

    /**
     * @brief Gets the total number of items in a list.
     * @param list Pointer to the list.
     * @return Returns the total number of items in the list.
     * @exception NULL_LIST_POINTER The list pointer is [NULL].
     */
    const list_get_count_f getCount;

    /**
     * @brief Gets if a list is empty.
     * @param list Pointer to the list.
     * @return Returns [true] if the list is empty, otherwise [false].
     * @exception NULL_LIST_POINTER The list pointer is [NULL].
     */
    const list_is_empty_f isEmpty;

    /**
     * @brief Adds a new item to a list.
     * @param list Pointer to the list.
     * @param value Pointer to the value to add into the list.
     * @exception NULL_LIST_POINTER The list pointer is [NULL.
     * @exception LIST_NODE_CREATION_FAILED Error allocating memory for list node.
     */
    const list_add_item_f add;

    /**
     * @brief Insert a new item in a list.
     * @param list Pointer to the list.
     * @param index Index where place the new item.
     * @param value Pointer to the value to insert.
     * @exception NULL_LIST_POINTER The list pointer is [NULL].
     * @exception INDEX_OUT_OF_RANGE Index is out of range.
     * @exception NULL_LIST_NODE_CREATION Error allocating memory for list node.
     */
    const list_insert_item_f insert;

    /**
     * @brief Removes an item from a list.
     * @param list Pointer to the list.
     * @param value Pointer to the value to remove in the list.
     * @exception NULL_LIST_POINTER The list pointer is [NULL].
     * @exception EMPTY_LIST List is empty.
     * @exception LIST_ITEM_NOT_FOUND List item not found.
     */
    const list_remove_item_f remove;

    /**
     * @brief Removes an item from a list by his index.
     * @param list Pointer to the list.
     * @param index Index of the item to remove.
     * @exception NULL_LIST_POINTER The list pointer is [NULL].
     * @exception EMPTY_LIST List is empty.
     * @exception INDEX_OUT_OF_RANGE Index is out of range.
     */
    const list_remove_item_at_f removeAt;

    /**
     * @brief Gets an item from a list.
     * @param list Pointer to the list.
     * @param index Index of the item in the list.
     * @return Returns the pointer to the item value.
     * @exception NULL_LIST_POINTER The list pointer is [NULL].
     * @exception EMPTY_LIST List is empty.
     * @exception INDEX_OUT_OF_RANGE Index is out of range.
     */
    const list_get_item_f get;

    /**
     * @brief Sets the value of an item in a list.
     * @param list Pointer to the list.
     * @param index Index of the item in the list.
     * @param value Pointer to the value to set in the item.
     * @exception NULL_LIST_POINTER The list pointer is [NULL].
     * @exception EMPTY_LIST List is empty.
     * @exception INDEX_OUT_OF_RANGE Index is out of range.
     */
    const list_set_item_f set;

    /**
     * @brief Gets the index of a item in a list.
     * @param list Pointer to the list.
     * @param value Pointer to the value to find index.
     * @returns Returns the index of the value.
     * @exception NULL_LIST_POINTER The list pointer is [NULL].
     * @exception EMPTY_LIST List is empty.
     * @exception LIST_ITEM_NOT_FOUND List item not found.
     */
    const list_get_item_index_f getIndex;

    /**
     * @brief Looks for the first item thats satisfy the comparison predicate in a list.
     * @param list Pointer to the list.
     * @param predicate Function comparer used to find the item.
     * @param ... Optional list of values to pass to function comparer.
     * @returns Returns the found item, otherwise [NULL].
     * @exception NULL_LIST_POINTER The list pointer is [NULL].
     * @exception NULL_FIND_ITEM_COMPARER_PREDICATE The find item comparer function is [NULL].
     */
    const list_find_item_f find;

    /**
     * @brief Looks for the first item thats satisfy the comparison predicate in a list.
     * @param list Pointer to the list.
     * @param predicate Function comparer used to find the item.
     * @param args List of values to pass to function comparer.
     * @returns Returns the found item, otherwise [NULL].
     * @exception NULL_LIST_POINTER The list pointer is [NULL].
     * @exception NULL_FIND_ITEM_COMPARER_PREDICATE The find item comparer function is [NULL].
     */
    const list_find_item_args_f findArgs;

    /**
     * @brief Creates an enumerator for a list.
     * @param list Pointer to the list.
     * @return Returns an enumerator pointing to the first item in the list.
     * @remarks Use the enumerator with the [readNextListItem] function to iterate the list.
     * @exception NULL_LIST_POINTER The list pointer is [NULL].
     * @exception LIST_ENUMERATOR_CREATION_FAILED Error allocating memory for the list enumerator.
     * @see list_service_t.readNext
     */
    const list_get_enumerator_f getEnumerator;

    /**
     * @brief Read the next item in a list using an enumerator.
     * @param enumerator Pointer to the list enumerator.
     * @param value Pointer to the pointer value of the readed item, or [NULL] if not item was readed.
     * @return Returns [true] if an item was readed, otherwise [false].
     * @exception NULL_LIST_ENUMERATOR_POINTER The list enumerator pointer is [NULL].
     * @see list_service_t.getEnumerator
     */
    const list_read_next_item_f readNext;
} list_service_t;

/// @brief Register and initializes the service.
void regisgterListService();
#endif
