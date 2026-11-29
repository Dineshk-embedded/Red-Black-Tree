/*******************************************************************************************************************************************************************
*Title			: Find Maximum
*Description		: This function finds the maximum data from the given Red Black tree.
*Prototype		: int find_maximum(emp_node *node, data_t *max, data_t *colour)
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h"

int find_maximum(emp_node *node, data_t *max, data_t *colour)
{
	if(node == NULL || max == NULL || colour == NULL || node->root == node->nil)
	return FAILURE;

	tree_t *temp = node->root;
	while(temp->right != node->nil)
	temp = temp->right;

	*max = temp->data;
	*colour = temp->color;
	return SUCCESS;
}
