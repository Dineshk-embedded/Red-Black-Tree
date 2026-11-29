#include "rbt.h"

int search(emp_node *node, data_t item)
{
    if(node == NULL || node->root == node->nil)
    return FAILURE;

    tree_t *temp = node->root;
    while(temp != node->nil)
    {
        if(item < temp->data)
        temp = temp->left;
        else if(item > temp->data)
        temp = temp->right;
        else 
        return SUCCESS;
    }

    return FAILURE;
}