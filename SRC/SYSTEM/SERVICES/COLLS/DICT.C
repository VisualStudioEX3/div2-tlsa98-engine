//! SYSTEM.DLL - System library for DIV Games Studio 2.
//! @copyright TLSA98 Engine (C) VisualStudioEX3, José Miguel Sánchez Fernández - 2022, 2026
//! @copyright DIV Games Studio 2 (C) Hammer Technologies, Daniel Navarro Medrano - 1998, 1999
/*!
    Dictionary container, using list_t.
*/

#include "../../H/SERVICES/LOGGER.H"
#include "../../H/SERVICES/COLLS/LIST.H"
#include "../../H/SERVICES/COLLS/DICT.H"

typedef list_t _dictionary_t;

typedef struct
{
    void *k;
    void *v;
} _dictionary_kv_t;

typedef struct
{
    dictionary_create_f create;
    dictionary_destroy_f destroy;
    dictionary_clear_f clear;
    dictionary_get_count_f getCount;
    dictionary_is_empty_f isEmpty;
    dictionary_add_item_f add;
    dictionary_key_exists_f exists;
    dictionary_remove_item_f remove;
    dictionary_get_item_f get;
    dictionary_set_item_f set;
    dictionary_get_enumerator_f getEnumerator;
    dictionary_read_next_item_f readNext;
} _dictionary_service_t;

#define assert_dictionary_is_not_null(dict) (assertm(dict != NULL, "The dictionary pointer is null."))
#define assert_dictionary_is_not_empty(dict) (assertm(listService->isEmpty((list_t *)dict), "The list is empty."))
#define assert_key_is_not_null(k) (assertm(k != NULL, "The dictionary key pointer is null."))
#define assert_key_found(item) (assertm(item != NULL, "Dictionary key not found."))
#define assert_find_item_predicate_function_is_not_null(predicate) (assertm(predicate != NULL, "The dictionary find item predicate function is null."))

static const logger_service_t *logger;
static const list_service_t *listService;
static _dictionary_service_t service;

static dictionary_t createDictionary()
{
    _dictionary_t *dict = (_dictionary_t *)listService->create();

    return (dictionary_t *)dict;
}

static void destroyDictionary(dictionary_t *dict)
{
    assert_dictionary_is_not_null(dict);

    listService->destroy((list_t *)dict);
}

static void clearDictionary(dictionary_t *dict)
{
    assert_dictionary_is_not_null(dict);

    listService->clear((list_t *)dict);
}

static int getDictionaryCount(const dictionary_t *dict)
{
    assert_dictionary_is_not_null(dict);

    return listService->getCount((list_t *)dict);
}

static bool isDictionaryEmpty(const dictionary_t *dict)
{
    assert_dictionary_is_not_null(dict);

    return listService->isEmpty((list_t *)dict);
}

static dictionary_kv_t *findDictionaryItem(const dictionary_t *dict, const void *k, const dictionary_find_item_predicate_f predicate)
{
    return (dictionary_kv_t *)listService->find((list_t *)dict, (list_find_item_predicate_f)predicate, k);
}

static bool existsDictionaryItem(const dictionary_t *dict, const void *k, const dictionary_find_item_predicate_f predicate)
{
    assert_dictionary_is_not_null(dict);
    assert_key_is_not_null(k);
    assert_find_item_predicate_function_is_not_null(predicate);

    return findDictionaryItem(dict, k, predicate) != NULL;
}

static void addDictionaryItem(dictionary_t *dict, const void *k, void *v, const dictionary_find_item_predicate_f predicate)
{
    assert_dictionary_is_not_null(dict);
    assert_key_is_not_null(k);
    assertm(existsDictionaryItem(dict, k, predicate), "Key already exists in dictionary.");
    assert_find_item_predicate_function_is_not_null(predicate);

    _dictionary_kv_t *item = malloc(sizeof(_dictionary_kv_t));

    assertm(item != NULL, "Error allocating memory for dictionary key-value pair item.");

    item->k = (void *)k;
    item->v = v;

    listService->add((dictionary_t *)dict, item);
}

static void removeDictionaryItem(dictionary_t *dict, const void *k, const dictionary_find_item_predicate_f predicate)
{
    assert_dictionary_is_not_null(dict);
    assert_dictionary_is_not_empty(dict);
    assert_key_is_not_null(k);
    assert_find_item_predicate_function_is_not_null(predicate);

    dictionary_kv_t *item = findDictionaryItem(dict, k, predicate);

    assert_key_found(item);

    listService->remove((dictionary_t *)dict, item);
}

static const void *getDictionaryItem(const dictionary_t *dict, const void *k, const dictionary_find_item_predicate_f predicate)
{
    assert_dictionary_is_not_null(dict);
    assert_dictionary_is_not_empty(dict);
    assert_key_is_not_null(k);
    assert_find_item_predicate_function_is_not_null(predicate);

    dictionary_kv_t *item = findDictionaryItem(dict, k, predicate);

    assert_key_found(item);

    return item->v;
}

static void setDictionaryItem(const dictionary_t *dict, const void *k, void *v, const dictionary_find_item_predicate_f predicate)
{
    assert_dictionary_is_not_null(dict);
    assert_dictionary_is_not_empty(dict);
    assert_key_is_not_null(k);
    assert_find_item_predicate_function_is_not_null(predicate);

    _dictionary_kv_t *item = (_dictionary_kv_t *)findDictionaryItem(dict, k, predicate);

    assert_key_found(item);

    item->v = v;
}

static dictionary_enumerator_t *getDictionaryEnumerator(const dictionary_t *dict)
{
    assert_dictionary_is_not_null(dict);

    return (dictionary_enumerator_t *)listService->getEnumerator((list_t *)dict);
}

static bool readNextDictionaryItem(dictionary_enumerator_t *enumerator, dictionary_kv_t **item)
{
    assertm(enumerator != NULL, "The dictionary enumerator pointer is null.");

    return listService->readNext((list_enumerator_t *)enumerator, (void *)&item);
}

void registerDictionaryService()
{
    logger = (logger_service_t *)getService(LOGGER_SERVICE);

    logger->debug("Initializing Dictionary service...");

    service.create = createDictionary;
    service.destroy = destroyDictionary;
    service.clear = clearDictionary;
    service.getCount = getDictionaryCount;
    service.isEmpty = isDictionaryEmpty;
    service.add = addDictionaryItem;
    service.exists = existsDictionaryItem;
    service.remove = removeDictionaryItem;
    service.get = getDictionaryItem;
    service.set = setDictionaryItem;
    service.getEnumerator = getDictionaryEnumerator;
    service.readNext = readNextDictionaryItem;

    addService(LIST_SERVICE, &service);

    logger->debug("Dictionary service initialized.");
}
