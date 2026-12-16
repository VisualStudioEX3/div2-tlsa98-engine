//! SYSTEM.DLL - System library for DIV Games Studio 2.
//! @copyright TLSA98 Engine (C) VisualStudioEX3, José Miguel Sánchez Fernández - 2022, 2026
//! @copyright DIV Games Studio 2 (C) Hammer Technologies, Daniel Navarro Medrano - 1998, 1999
/*!
    Dictionary container.
*/

#ifndef __SYSTEM_DLL_COLLECTIONS_DICTIONARY_H_
#define __SYSTEM_DLL_COLLECTIONS_DICTIONARY_H_

#include "../../ENGINE.H"

/// @brief Dictionary service id.
#define DICTIONARY_SERVICE 1101

/**
 * @brief Dictionary container.
 * @remarks A dictionary container that stores key-value pairs.
 */
typedef void *dictionary_t;

/**
 * @brief Dictionary key-value pair item.
 */
typedef struct
{
    /// @brief Key.
    const void *k;
    /// @brief Value.
    const void *v;
} dictionary_kv_t;

/**
 * @brief Dictionary enumerator.
 * @remarks An enumerator object to iterate each item sequentially.
 * @see dictionary_service_t.getEnumerator
 * @see dictionary_service_t.readNext
 */
typedef void *dictionary_enumerator_t;

typedef dictionary_t *(*dictionary_create_f)(void);
typedef void (*dictionary_destroy_f)(const dictionary_t *);
typedef void (*dictionary_clear_f)(const dictionary_t *);
typedef int (*dictionary_get_count_f)(const dictionary_t *);
typedef bool (*dictionary_is_empty_f)(const dictionary_t *);
typedef void (*dictionary_add_item_f)(dictionary_t *, const void *, void *);
typedef bool (*dictionary_item_exists_f)(const dictionary_t *, const void *);
typedef void (*dictionary_remove_item_f)(dictionary_t *, const void *);
typedef void *(*dictionary_get_item_f)(const dictionary_t *, const void *);
typedef void (*dictionary_set_item_f)(const dictionary_t *, const void *, void *);
typedef dictionary_enumerator_t *(*dictionary_get_enumerator_f)(const dictionary_t *);
typedef bool (*dictionary_read_next_item_f)(dictionary_enumerator_t, dictionary_kv_t **);

/// @brief Dictionary service.
typedef struct
{
    /**
     * @brief Creates a new dictionary.
     * @return Returns a pointer to the new dictionary created.
     * @exception DICTIONARY_CREATION_FAILED Error allocating memory for dictionary.
     */
    const dictionary_create_f *create;

    /**
     * @brief Destroys a dictionary.
     * @param dictionary Pointer to the dictionary to destroy.
     * @remarks Clears the content and free the memory allocated by the dictionary.
     * @exception NULL_DICTIONARY_POINTER The dictionary pointer is [NULL].
     */
    const dictionary_destroy_f *destroy;

    /**
     * @brief Clears the content of a dictionary.
     * @param dictionary Pointer to the dictionary to clear.
     * @remarks This function removes all items but not release the dictionary. Use [clearDictionary] method to release the dictionary and their memory allocated.
     * @exception NULL_DICTIONARY_POINTER The dictionary pointer is [NULL].
     */
    const dictionary_clear_f *clear;

    /**
     * @brief Gets the total number of items in a dictionary.
     * @param dictionary Pointer to the dictionary.
     * @return Returns the total number of items in the dictionary.
     * @exception NULL_DICTIONARY_POINTER The dictionary pointer is [NULL].
     */
    const dictionary_get_count_f *getCount;

    /**
     * @brief Gets if a dictionary is empty.
     * @param dictionary Pointer to the dictionary.
     * @return Returns [true] if the dictionary is empty, otherwise [false].
     * @exception NULL_DICTIONARY_POINTER The dictionary pointer is [NULL].
     */
    const dictionary_is_empty_f *isEmpty;

    /**
     * @brief Adds a new item to a dictionary.
     * @param dictionary Pointer to the dictionary.
     * @param key Key value to identify the item.
     * @param value Pointer to the value to add into the dictionary.
     * @exception NULL_DICTIONARY_POINTER The dictionary pointer is [NULL].
     * @exception DICTIONARY_NODE_CREATION_FAILED Error allocating memory for dictionary node.
     * @exception DUPLICATED_KEY The key already exists in dictionary.
     */
    const dictionary_add_item_f *add;

    /**
     * @brief Looks if a key exists in a dictionary.
     * @param dictionary Pointer to the dictionary.
     * @param key Key value of the item to find.
     * @returns Returns [true] if an item with the specified key exists, otherwise [false].
     * @exception NULL_DICTIONARY_POINTER The dictionary pointer is [NULL].
     */
    const dictionary_item_exists_f *exists;

    /**
     * @brief Removes an item from a dictionary.
     * @param dictionary Pointer to the dictionary.
     * @param key Key value to the item to remove.
     * @exception NULL_DICTIONARY_POINTER The dictionary pointer is [NULL].
     * @exception EMPTY_DICTIONARY Dictionary is empty.
     * @exception KEY_NOT_FOUND Key not found in dictionary.
     */
    const dictionary_remove_item_f *remove;

    /**
     * @brief Gets an item from a dictionary.
     * @param dictionary Pointer to the dictionary.
     * @param key Key value to the item to read.
     * @return Returns the pointer to the item value.
     * @exception NULL_DICTIONARY_POINTER The dictionary pointer is [NULL].
     * @exception EMPTY_DICTIONARY Dictionary is empty.
     * @exception KEY_NOT_FOUND Key not found in dictionary.
     */
    const dictionary_get_item_f *get;

    /**
     * @brief Sets the value of an item in a dictionary.
     * @param dictionary Pointer to the dictionary.
     * @param key Key value of the item to update.
     * @param value Pointer to the value to set in the item.
     * @exception NULL_DICTIONARY_POINTER The dictionary pointer is [NULL].
     * @exception EMPTY_DICTIONARY Dictionary is empty.
     * @exception KEY_NOT_FOUND Key not found in dictionary.
     */
    const dictionary_set_item_f *set;

    /**
     * @brief Creates an enumerator for a dictionary.
     * @param dictionary Pointer to the dictionary.
     * @return Returns an enumerator pointing to the first item in the dictionary.
     * @remarks Use the enumerator with the [readNextDictionaryItem] function to iterate the dictionary.
     * @exception NULL_DICTIONARY_POINTER The dictionary pointer is [NULL].
     * @exception DICTIONARY_ENUMERATOR_CREATION_FAILED Error allocating memory for the dictionary enumerator.
     * @see dictionary_service_t.readNext
     */
    const dictionary_get_enumerator_f *getEnumerator;

    /**
     * @brief Read the next item in a dictionary using an enumerator.
     * @param enumerator Pointer to the dictionary enumerator.
     * @param item Pointer to the readed pointer key-value pair, or [NULL] if not item was readed.
     * @return Returns [true] if an item was readed, otherwise [false].
     * @exception NULL_DICTIONARY_ENUMERATOR_POINTER The dictionary enumerator pointer is [NULL].
     * @see dictionary_service_t.getEnumerator
     */
    const dictionary_enumerator_t *readNext;
} dictionary_service_t;

/// @brief Register and initializes the service.
void registerDictionaryService();

#endif
