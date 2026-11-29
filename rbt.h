/***************************************************************************************************************************************************************
*Title		: This the header file for the Red Black Tree
****************************************************************************************************************************************************************/
#ifndef RBT_H
#define RBT_H
#define SUCCESS 0
#define FAILURE -1
#define DUPLICATE -2
#include<stdio.h>
#include<stdlib.h>

typedef enum{
	black,
	red
}Color;

typedef int data_t;

typedef struct node{
	struct node *left;
	data_t data;
	struct node *right;
	Color color;
	struct node *parent;
}tree_t;

typedef struct{
	tree_t *root;
	tree_t *nil;
}emp_node;

/* keep all the prototypes of the functions here */
int insert(data_t item,emp_node *node);
int find_maximum(emp_node *node, data_t *max, data_t *colour);
int find_minimum(emp_node *node, data_t *min, data_t *colour);
int delete_maximum(emp_node *node);
int delete_minimum(emp_node *node);
int delete(emp_node *node, data_t item);
int search(emp_node *node, data_t item);
void print_inorder(tree_t *root);


int intialize_nil(emp_node *n);
void insert_fixup(emp_node *node, tree_t *new_node);
void delete_fixup(emp_node *node, tree_t *target);
void right_rotate(emp_node *node, tree_t *new_node);
void left_rotate(emp_node *node, tree_t *new_node);

void transplant(emp_node *node, tree_t *sub1, tree_t *sub2);
tree_t *finding_minimum(emp_node *node, tree_t *curr);
#endif
