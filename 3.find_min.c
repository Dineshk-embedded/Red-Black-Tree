/*******************************************************************************************************************************************************************
*Title			: Find Minimum
*Description		: This function finds the minimum data from the given Red Black tree.
*Prototype		: int find_minimum(emp_node *node, data_t *min, data_t *colour)
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h"

int find_minimum(emp_node *node, data_t *min, data_t *colour)
{
	if(node == NULL || min == NULL || colour == NULL || node->root == node->nil)
	return FAILURE;

	tree_t *temp = node->root;
	while(temp->left != node->nil)
	temp = temp->left;

	*min = temp->data;
	*colour = temp->color;
	return SUCCESS;
}
