/*******************************************************************************************************************************************************************
*Title			: Delete Minimum
*Description		: This function deletes the minimum data from the given Red Black tree.
*Prototype		: int delete_minimum(emp_node *node)
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h"

int delete_minimum(emp_node *node)
{
	if(node == NULL || node->root == node->nil)
	return FAILURE;

	tree_t *temp = node->root;
	while(temp->left != node->nil)
	temp = temp->left;

	return delete(node, temp->data);		// delete() also fixes the colours.
}
