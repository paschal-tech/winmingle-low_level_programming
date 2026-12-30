#include "hash_tables.h"

/*
 * insert_sorted - Inserts a node into the sorted doubly linked list.
 * @ht: Pointer to the sorted hash table.
 * @node: Node to insert.
 */
static void insert_sorted(shash_table_t *ht, shash_node_t *node)
{
	shash_node_t *curr;

	node->sprev = NULL;
	node->snext = NULL;

	if (ht->shead == NULL)
	{
		ht->shead = node;
		ht->stail = node;
		return;
	}

	curr = ht->shead;
	while (curr != NULL && strcmp(curr->key, node->key) < 0)
		curr = curr->snext;


	if (curr == ht->shead)
	{
		node->snext = ht->shead;
		ht->shead->sprev = node;
		ht->shead = node;
	}
	else if (curr == NULL)
	{
		node->sprev = ht->stail;
		ht->stail->snext = node;
		ht->stail = node;
	}
	else
	{
		node->sprev = curr->sprev;
		node->snext = curr;
		curr->sprev->snext = node;
		curr->sprev = node;
	}
}

/*
 * shash_table_create - Creates a sorted hash table.
 * @size: Size of the bucket array.
 *
 * Return: Pointer to the new sorted hash table, or NULL on failure.
 */
shash_table_t *shash_table_create(unsigned long int size)
{
	shash_table_t *ht;
	unsigned long int i;

	if (size == 0)
		return (NULL);

	ht = malloc(sizeof(shash_table_t));
	if (ht == NULL)
		return (NULL);


	ht->size = size;
	ht->shead = NULL;
	ht->stail = NULL;
	ht->array = malloc(sizeof(shash_node_t *) * size);
	if (ht->array == NULL)
	{
		free(ht);
		return (NULL);

	}


	for (i = 0; i < size; i++)
		ht->array[i] = NULL;

	return (ht);
}

/*
 * shash_table_set - Adds or updates a key/value pair in a sorted hash table.
 * @ht: Pointer to the sorted hash table.
 * @key: Non-empty key string.
 * @value: Value string (duplicated; may be empty).
 *
 * Return: 1 on success, 0 on failure.
 */
int shash_table_set(shash_table_t *ht, const char *key, const char *value)
{
	shash_node_t *node, *curr;
	char *value_copy;
	unsigned long int index;

	if (ht == NULL || ht->array == NULL || ht->size == 0 ||
			key == NULL || *key == '\0' || value == NULL)
		return (0);

	value_copy = strdup(value);
	if (value_copy == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	curr = ht->array[index];
	while (curr != NULL)
	{
		if (strcmp(curr->key, key) == 0)
		{
			free(curr->value);
			curr->value = value_copy;
			return (1);
		}
		curr = curr->next;
	}


	node = malloc(sizeof(shash_node_t));
	if (node == NULL)
	{
		free(value_copy);
		return (0);
	}


	node->key = strdup(key);
	if (node->key == NULL)
	{
		free(value_copy);
		free(node);
		return (0);
	}


	node->value = value_copy;
	node->next = ht->array[index];
	ht->array[index] = node;

	insert_sorted(ht, node);
	return (1);
}

/*
 * shash_table_get - Retrieves the value associated with a key.
 * @ht: Pointer to the sorted hash table.
 * @key: Key to search for.
 *  
 * Return: Value string if found, otherwise NULL.
 */
char *shash_table_get(const shash_table_t *ht, const char *key)
{
	shash_node_t *curr;
	unsigned long int index;


	if (ht == NULL || ht->array == NULL || ht->size == 0 ||
			key == NULL || *key == '\0')
		return (NULL);


	index = key_index((const unsigned char *)key, ht->size);
	curr = ht->array[index];
	while (curr != NULL)
	{
		if (strcmp(curr->key, key) == 0)
			return (curr->value);
		curr = curr->next;
	}


	return (NULL);
}

/*
 * shash_table_print - Prints the sorted hash table in ascending key order.
 * @ht: Pointer to the sorted hash table.
 */
void shash_table_print(const shash_table_t *ht)
{
	shash_node_t *curr;
	int first = 1;

	if (ht == NULL)
		return;

	printf("{");
	curr = ht->shead;
	while (curr != NULL)
	{
		if (!first)
			printf(", ");
		printf("'%s': '%s'", curr->key, curr->value);
		first = 0;
		curr = curr->snext;
	}
								printf("}\n");
}

/*
 *  shash_table_print_rev - Prints the sorted hash table in reverse key order.
 *  @ht: Pointer to the sorted hash table.
 */
void shash_table_print_rev(const shash_table_t *ht)
{
	shash_node_t *curr;
	int first = 1;

	if (ht == NULL)
		return;

	printf("{");
	curr = ht->stail;
	while (curr != NULL)
	{
		if (!first)
			printf(", ");
		printf("'%s': '%s'", curr->key, curr->value);
		first = 0;
		curr = curr->sprev;
	}
	printf("}\n");
}

/*
 * shash_table_delete - Deletes a sorted hash table and frees all memory.
 * @ht: Pointer to the sorted hash table.
 */
void shash_table_delete(shash_table_t *ht)
{
	shash_node_t *curr, *next;


	if (ht == NULL)
		return;


	curr = ht->shead;
	while (curr != NULL)
	{
		next = curr->snext;
		free(curr->key);
		free(curr->value);
		free(curr);
		curr = next;
	}


	free(ht->array);
	free(ht);
}
