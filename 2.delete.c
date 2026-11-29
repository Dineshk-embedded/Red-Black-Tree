/*******************************************************************************************************************************************************************
*Title			: Deletion
*Description		: This function performs deleting of the given data from the given Red Black tree.
*Prototype		: int delete(emp_node *node, data_t item)
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h"

int delete(emp_node *node, data_t item)
{
	if(node == NULL || node->root == node->nil)
	return FAILURE;

	tree_t *target = node->root;
	while(target != node->nil && target->data != item)                       // searching the item.
	{
		if(item < target->data)
        target = target->left;
        else if(item > target->data)
        target = target->right;
	}

	if(target == node->nil)
	return FAILURE;

	tree_t *mov = target;
	Color mov_color = mov->color;
	tree_t *rep;

	if(target->left == node->nil)                // no left child.
	{
		rep = target->right;
		transplant(node,target,target->right);
	}
	else if(target->right == node->nil)          // no right child.
	{
		rep = target->left;
		transplant(node,target,target->left);
	}
	else                                         // both present.
	{
		mov = finding_minimum(node,target->right);     // find the successor.
		mov_color = mov->color;
		rep = mov->right;

		if(mov->parent == target)                // for nil.
		rep->parent = mov;
		else
		{
			transplant(node,mov,mov->right);
			mov->right = target->right;
			mov->right->parent = mov;
		}

		transplant(node,target,mov);
		mov->left = target->left;
		mov->left->parent = mov;
		mov->color = target->color;
	}

	free(target);

	if(mov_color == black)
	delete_fixup(node, rep);

	return SUCCESS;
}

void transplant(emp_node *node, tree_t *sub1, tree_t *sub2)
{
	if(sub1->parent == node->nil)          // root node.
	node->root = sub2;
	else if(sub1 == sub1->parent->left)    // left node.
	sub1->parent->left = sub2;
	else
	sub1->parent->right = sub2;            // right node.

	sub2->parent = sub1->parent;
}

tree_t *finding_minimum(emp_node *node, tree_t *curr)
{
	while(curr->left != node->nil)
	curr = curr->left;

	return curr;
}
