//! SYSTEM.DLL - System library for DIV Games Studio 2.
//! @copyright TLSA98 Engine (C) VisualStudioEX3, José Miguel Sánchez Fernández - 2022, 2026
//! @copyright DIV Games Studio 2 (C) Hammer Technologies, Daniel Navarro Medrano - 1998, 1999
/*!
    List container, implemented as single linked list.
*/

#include "../../H/SERVICES/LOGGER.H"
#include "../../H/SERVICES/COLLS/LIST.H"

typedef struct __list_node_t
{
    void *value;
    struct __list_node_t *next;
} _list_node_t;

typedef struct
{
    _list_node_t *head;
    _list_node_t *tail;
    int count;
    // 4 bytes wasted by memory alignment (Alignment: 8 bytes).
} _list_t;

typedef struct
{
    const _list_t *list;
    _list_node_t *current;
} _list_enumerator_t;

typedef struct
{
    list_create_f create;
    list_destroy_f destroy;
    list_clear_f clear;
    list_get_count_f getCount;
    list_is_empty_f isEmpty;
    list_add_item_f add;
    list_insert_item_f insert;
    list_remove_item_f remove;
    list_remove_item_at_f removeAt;
    list_get_item_f get;
    list_set_item_f set;
    list_get_item_index_f getIndex;
    list_find_item_f find;
    list_find_item_args_f findArgs;
    list_get_enumerator_f getEnumerator;
    list_read_next_item_f readNext;
} _list_service_t;

#define assert_list_is_not_null(list) (assertm(list != NULL, "The list pointer is null."))
#define assert_list_is_not_empty(list) (assertm(((_list_t *)list)->count > 0, "The list is empty."))
#define assert_valid_index(list, index) (assertm1(((index >= 0) && (index < ((_list_t *)list)->count)), "Index is out of range (index: %d).", index))
#define assert_node_is_created(node) (assertm(node != NULL, "Error allocating memory for list node."))
#define assert_node_is_found(node) (assertm(node != NULL, "List item not found."))
#define assert_find_item_comparer_function_is_not_null(predicate) (assertm(predicate != NULL, "The list find item comparer function is null."))

static const logger_service_t *logger;
static _list_service_t service;

static list_t *createList()
{
    _list_t *list = malloc(sizeof(_list_t));

    assertm(list != NULL, "Error allocating memory for list.");

    list->head = list->tail = NULL;
    list->count = 0;

    return (list_t *)list;
}

static void destroyList(list_t *list)
{
    assert_list_is_not_null(list);

    clearList(list);
    free(list);
}

static void clearList(list_t *list)
{
    assert_list_is_not_null(list);

    _list_t *ls = (_list_t *)list;
    _list_node_t *node = ls->head;
    _list_node_t *next;

    while (node != NULL)
    {
        next = node->next;
        free(node);
        node = next;
    }

    ls->count = 0;
}

static int getListCount(const list_t *list)
{
    assert_list_is_not_null(list);

    return ((_list_t *)list)->count;
}

static bool isListEmpty(const list_t *list)
{
    assert_list_is_not_null(list);

    return ((_list_t *)list)->count == 0;
}

static void addListItem(list_t *list, void *value)
{
    assert_list_is_not_null(list);

    _list_t *ls = (_list_t *)list;
    _list_node_t *node = malloc(sizeof(_list_node_t));

    assert_node_is_created(node);

    node->value = value;
    node->next = NULL;

    if (ls->head == NULL)
        ls->head = ls->tail = node;
    else
        ls->tail = ls->tail->next = node;

    ls->count++;
}

static void insertListItem(list_t *list, const int index, void *value)
{
    assert_list_is_not_null(list);
    assert_list_is_not_empty(list);
    assert_valid_index(list, index);

    _list_t *ls = (_list_t *)list;
    _list_node_t *cur = ls->head;
    _list_node_t *node = malloc(sizeof(_list_node_t));
    int i;

    assert_node_is_created(node);

    for (i = 0; i < index; i++)
        cur = cur->next;

    node->value = (void *)value;
    node->next = cur->next;
    cur->next = node;

    if (cur == ls->tail)
        ls->tail = node;

    ls->count++;
}

static void removeListItem(list_t *list, const void *value)
{
    assert_list_is_not_null(list);
    assert_list_is_not_empty(list);

    _list_t *ls = (_list_t *)list;
    _list_node_t *node = ls->head;
    _list_node_t *prev = NULL;

    while (node->value != value)
    {
        node = node->next;
        assert_node_is_found(node);
        prev = node;
    }

    if (node == ls->head)
        ls->head = node->next;
    else if (node == ls->tail)
        ls->tail = prev;
    else
        prev->next = node->next;

    free(node);
    ls->count--;
}

static void removeListItemAt(list_t *list, const int index)
{
    assert_list_is_not_null(list);
    assert_list_is_not_empty(list);
    assert_valid_index(list, index);

    _list_t *ls = (_list_t *)list;
    _list_node_t *node = ls->head;
    _list_node_t *prev = NULL;
    int i;

    for (i = 0; i < index; i++)
    {
        node = node->next;
        prev = node;
    }

    if (node == ls->head)
        ls->head = node->next;
    else if (node == ls->tail)
        ls->tail = prev;
    else
        prev->next = node->next;

    free(node);
    ls->count--;
}

static void *getListItem(const list_t *list, const int index)
{
    assert_list_is_not_null(list);
    assert_list_is_not_empty(list);
    assert_valid_index(list, index);

    const _list_t *ls = (_list_t *)list;
    const _list_node_t *node = ls->head;
    int i;

    for (i = 0; i < index; i++)
        node = node->next;

    return node->value;
}

static void setListItem(const list_t *list, const int index, void *value)
{
    assert_list_is_not_null(list);
    assert_list_is_not_empty(list);
    assert_valid_index(list, index);

    const _list_t *ls = (_list_t *)list;
    _list_node_t *node = ls->head;
    int i;

    for (i = 0; i < index; i++)
        node = node->next;

    node->value = value;
}

static int getListItemIndex(const list_t *list, const void *value)
{
    assert_list_is_not_null(list);
    assert_list_is_not_empty(list);

    const _list_t *ls = (_list_t *)list;
    _list_node_t *node = ls->head;
    int i;

    for (i = 0; i < ls->count; i++)
        if (node->value == value)
            break;

    assert_node_is_found(node);

    return i;
}

static void *findListItem(const list_t *list, const list_find_item_comparer_f predicate, ...)
{
    assert_list_is_not_null(list);
    assert_find_item_comparer_function_is_not_null(predicate);

    va_list args;

    va_copy(args, predicate);
    void *value = findListItemArgs(list, predicate, args);
    va_end(args);

    return value;
}

static void *findListItemArgs(const list_t *list, const list_find_item_comparer_f predicate, va_list args)
{
    assert_list_is_not_null(list);
    assert_find_item_comparer_function_is_not_null(predicate);

    const _list_t *ls = (_list_t *)list;
    _list_node_t *node = ls->head;

    while (node != NULL && !predicate(node->value, args))
        node = node->next;

    return node != NULL
               ? node->value
               : NULL;
}

static list_enumerator_t *getListEnumerator(const list_t *list)
{
    assert_list_is_not_null(list);

    const _list_t *_list = (const _list_t *)list;
    _list_enumerator_t *enumerator = malloc(sizeof(_list_enumerator_t));

    assertm(enumerator != NULL, "Error allocating memory for the list enumerator.");

    enumerator->list = (const _list_t *)list;
    enumerator->current = _list->head;

    return (list_enumerator_t)enumerator;
}

static bool readNextListItem(list_enumerator_t *enumerator, void **value)
{
    assertm(enumerator != NULL, "The list enumerator pointer is null.");

    _list_enumerator_t *_enumerator = (_list_enumerator_t *)enumerator;

    if (_enumerator->current != NULL)
    {
        *value = _enumerator->current->value;
        _enumerator->current = _enumerator->current->next;
    }
    else
        value = NULL;

    return value != NULL;
}

void regisgterListService()
{
    logger = (logger_service_t *)getService(LOGGER_SERVICE);

    logger->debug("Initializing List service...");

    service.create = createList;
    service.destroy = destroyList;
    service.clear = clearList;
    service.getCount = getListCount;
    service.isEmpty = isListEmpty;
    service.add = addListItem;
    service.insert = insertListItem;
    service.remove = removeListItem;
    service.removeAt = removeListItemAt;
    service.get = getListItem;
    service.set = setListItem;
    service.getIndex = getListItemIndex;
    service.find = findListItem;
    service.findArgs = findListItemArgs;
    service.getEnumerator = getListEnumerator;
    service.readNext = readNextListItem;

    addService(LIST_SERVICE, &service);

    logger->debug("List service initialized.");
}
