#include "rbt.h"

void left_rotate(emp_node *node, tree_t *new_node)
{
	tree_t *temp = new_node->right;
	new_node->right = temp->left;
	if(temp->left != node->nil)
	temp->left->parent = new_node;

	temp->parent = new_node->parent;
	if(new_node->parent == node->nil)
	node->root = temp;
	else if(new_node == new_node->parent->left)
	new_node->parent->left = temp;
	else
	new_node->parent->right = temp;

	temp->left = new_node;
	new_node->parent = temp;

}

void right_rotate(emp_node *node, tree_t *new_node)
{
	tree_t *temp = new_node->left;
	new_node->left = temp->right;

	if(temp->right != node->nil)
	temp->right->parent = new_node;

	temp->parent = new_node->parent;
	if(new_node->parent == node->nil)
	node->root = temp;
	else if(new_node == new_node->parent->right)
	new_node->parent->right = temp;
	else
	new_node->parent->left = temp;

	temp->right = new_node;
	new_node->parent = temp;
}

void insert_fixup(emp_node *node, tree_t *new_node)
{
	while(new_node->parent->color == red)
	{
		tree_t *par = new_node->parent;
		tree_t *grand_par = par->parent;

		if(par == grand_par->left)                  //parent is left child
		{
			tree_t *uncle = grand_par->right;
			if(uncle->color == red)                 // change colour
			{
				par->color = black;
				uncle->color = black;
				grand_par->color = red;
				new_node = grand_par;				// move up.
			}
			else
			{
				if(new_node == par->right)
				{
					new_node = par;                    // inner child
					left_rotate(node,new_node);
					par = new_node->parent;
				}

				par->color = black;                   // outer child
				grand_par->color = red;
				right_rotate(node,grand_par);

			}
		}
		else									// parent is right child.
		{
			tree_t *uncle = grand_par->left;
			if (uncle->color == red)            // Case 1: recolor
			{
				par->color = black;
				uncle->color = black;
				grand_par->color = red;
				new_node = grand_par;
			}
			else
			{
				if (new_node == par->left)          // Case 2: inner child
				{
					new_node = par;
					right_rotate(node,new_node);
					par = new_node->parent;
				}
				par->color = black;
				grand_par->color = red;
				left_rotate(node,grand_par);
			}
		}
	}

	node->root->color = black;
}

void delete_fixup(emp_node *node, tree_t *target)
{
    while(target != node->root && target->color == black)
    {
        if(target == target->parent->left)            // left node.
        {
            tree_t *sibling = target->parent->right;
            if(sibling->color == red)                 // case 1.
            {
                sibling->color = black;
                target->parent->color = red;
                left_rotate(node,target->parent);
                sibling = target->parent->right;
            }

            if(sibling->left->color == black && sibling->right->color == black)      // Case 2     
			{
				sibling->color = red;
				target = target->parent;                // move up
			}
            else
			{
				if(sibling->right->color == black)      // Case 3
				{
					sibling->left->color = black;
					sibling->color = red;
					right_rotate(node, sibling);
					sibling = target->parent->right;
				}

				sibling->color = target->parent->color;      // Case 4
				target->parent->color = black;
				sibling->right->color = black;
				left_rotate(node, target->parent);
				target = node->root;                         // done
			}
        }
        else
        {
            tree_t *sibling = target->parent->left;
            if(sibling->color == red)                   // Case 1
			{
				sibling->color = black;
				target->parent->color = red;
				right_rotate(node, target->parent);
				sibling = target->parent->left;
			}

            if(sibling->left->color == black && sibling->right->color == black)          // Case 2
			{
				sibling->color = red;
				target = target->parent;
			}
            else
            {
                if(sibling->left->color == black)       // Case 3
				{
					sibling->right->color = black;
					sibling->color = red;
					left_rotate(node, sibling);
					sibling = target->parent->left;
				}

                sibling->color = target->parent->color;      // Case 4
				target->parent->color = black;
				sibling->left->color = black;
				right_rotate(node, target->parent);
				target = node->root;
            }
        }
    }

    target->color = black;
}