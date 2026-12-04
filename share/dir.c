/*
 * Copyright (C) 2003-2010 Neverball authors
 *
 * NEVERBALL is  free software; you can redistribute  it and/or modify
 * it under the  terms of the GNU General  Public License as published
 * by the Free  Software Foundation; either version 2  of the License,
 * or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT  ANY  WARRANTY;  without   even  the  implied  warranty  of
 * MERCHANTABILITY or  FITNESS FOR A PARTICULAR PURPOSE.   See the GNU
 * General Public License for more details.
 */

#include <dirent.h>

#include <string.h>
#include <stdlib.h>
#include <assert.h>

#include "dir.h"
#include "common.h"
#include "strbuf/joinstr.h"
#include "log.h"

/*
 * HACK: MinGW provides numerous POSIX extensions to MSVCRT, including
 * dirent.h, so parasti ever so lazily has not bothered to port the
 * code below to FindFirstFile et al.
 */

struct dir_item *dir_item_new(void)
{
    return calloc(1, sizeof (struct dir_item));
}

void dir_item_free(struct dir_item **item_ptr)
{
    if (item_ptr && *item_ptr)
    {
        struct dir_item *item = *item_ptr;
        
        if (item->path)
        {
            // That's a bug.
            log_printf("Potential leak: freeing a dir item with a path\n");
        }

        if (item->data)
        {
            // That's also a bug.
            log_printf("Potential leak: freeing a dir item with data\n");
        }

        free(item);
        item = NULL;

        *item_ptr = NULL;
    }
}

/*
 * Enumerate files in a system directory. Returns a List of allocated dir_items.
 */
List dir_list_files(const char *path)
{
    DIR *dir;
    List list = NULL;

    if ((dir = opendir(path)))
    {
        struct dirent *ent;

        while ((ent = readdir(dir)))
        {
            if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0)
                continue;

            struct dir_item *item = dir_item_new();

            if (!item)
                continue;

            item->path = strdup(ent->d_name);

            if (!item->path)
            {
                log_printf("dir_list_files: strdup failure\n");
                dir_item_free(&item);
                continue;
            }

            STRBUF full = joinstr_3(path, "/", ent->d_name);

            item->mtime = file_mtime(CSTR(full));

            if (!list_push(&list, item))
            {
                free(item->path);
                item->path = NULL;

                dir_item_free(&item);
            }
        }

        closedir(dir);
    }

    return list;
}

/*
 * Free the allocated filenames and the List cells.
 */
void dir_list_free(List list)
{
    while (list)
    {
        if (list->data)
        {
            struct dir_item *item = list->data;

            free(item->path);
            item->path = NULL;

            dir_item_free(&item);

            list->data = NULL;
        }

        list = list_rest(list);
    }
}

/*
 * Add a struct dir_item to the given Array.
 */
static struct dir_item *add_item(Array items, const char *dir, struct dir_item *i_item)
{
    struct dir_item *o_item;

    if (!items || !i_item)
        return NULL;

    o_item = array_add(items);

    if (!o_item)
        return NULL;

    o_item->path = path_join(dir ? dir : "", i_item->path);
    o_item->mtime = i_item->mtime;
    o_item->data = NULL;

    return o_item;
}

/*
 * Remove a struct dir_item from the given array.
 */
static void del_item(Array items)
{
    struct dir_item *item;

    if (!items || array_len(items) <= 0)
        return;

    item = array_get(items, array_len(items) - 1);

    if (item)
    {
        if (item->path)
        {
            free((void *) item->path);
            item->path = NULL;
        }
        item->data = NULL;
    }

    array_del(items);
}

/*
 * Enumerate files in a directory. Returns an Array of struct dir_item.
 *
 * By passing `list_files`, an arbitrary list may be turned into an Array
 * of struct dir_item. By passing `filter`, any struct dir_item may be
 * excluded from the final Array.
 */
Array dir_scan(const char *path,
               int  (*filter)    (struct dir_item *),
               List (*list_files)(const char *),
               void (*free_files)(List))
{
    List files, file;
    Array items = NULL;

    assert((list_files && free_files) || (!list_files && !free_files));

    if (!list_files) list_files = dir_list_files;
    if (!free_files) free_files = dir_list_free;

    items = array_new(sizeof (struct dir_item));

    if (items && (files = list_files(path)))
    {
        for (file = files; file; file = file->next)
        {
            struct dir_item *item;

            item = add_item(items, path, file->data);

            if (item)
            {
                if (filter && !filter(item))
                    del_item(items);
            }
        }

        free_files(files);
    }

    return items;
}

/*
 * Free the Array of struct dir_item.
 */
void dir_free(Array items)
{
    if (!items)
        return;

    while (array_len(items))
        del_item(items);

    array_free(items);
}

/*
 * Test existence of a system directory.
 */
int dir_exists(const char *path)
{
    DIR *dir;

    if ((dir = opendir(path)))
    {
        closedir(dir);
        return 1;
    }
    return 0;
}
