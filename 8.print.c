#include "rbt.h"
void print_inorder(tree_t *root)
{
	if(root == NULL || root == root->left)          // this is nil (it points to itself)
		return;

	print_inorder(root->left);
	printf("%d(%c) ", root->data, root->color == red ? 'R' : 'B');
	print_inorder(root->right);
}