/*******************************************************************************************************************************************************************
*Title			: Insertion
*Description		: This function performs inserting the new data into the given Red Black tree.
*Prototype		: int insert(data_t item,emp_node *node)
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h"

int insert(data_t item,emp_node *node)
{
	if(node == NULL)
	return FAILURE;

	tree_t *New_Node = malloc(sizeof(tree_t));
	if(New_Node == NULL)
	return FAILURE;

	New_Node->color = red;
	New_Node->left = node->nil;
	New_Node->right = node->nil;
	New_Node->parent = node->nil;
	New_Node->data = item;

	tree_t *curr = node->root;
	tree_t *prev = node->nil;

	while(curr != node->nil)
    {
		prev = curr;
        if(item < curr->data)
		curr = curr->left;
		else if(item > curr->data)
		curr = curr->right;
        else
        {
            free(New_Node);
            return DUPLICATE;
        }
    }
	New_Node->parent = prev;

	if(prev == node->nil)
	node->root = New_Node;                // Empty tree.
	else if(item < prev->data)
	prev->left = New_Node;
	else
	prev->right = New_Node;

	insert_fixup(node,New_Node);
	return SUCCESS;
}

int intialize_nil(emp_node *n) 
{
	n->nil = malloc(sizeof(tree_t));
	if(n->nil == NULL)
	return FAILURE;

	n->nil->color = black;
	n->nil->data = 0;
	n->nil->left = n->nil;
	n->nil->right = n->nil;
	n->nil->parent = n->nil;

	n->root = n->nil;
	return SUCCESS;
}
