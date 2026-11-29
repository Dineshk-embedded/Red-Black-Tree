/*******************************************************************************************************************************************************************
*Title			: Delete Maximum
*Description		: This function deletes the maximum data from the given Red Black tree.
*Prototype		: int delete_maximum(emp_node *node)
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h"

int delete_maximum(emp_node *node)
{
	if(node == NULL || node->root == node->nil)
	return FAILURE;

	tree_t *temp = node->root;
	while(temp->right != node->nil)
	temp = temp->right;

	return delete(node, temp->data);		// delete() also fixes the colours.
}
