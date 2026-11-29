/**************************************************************************************************************************************************************
* Name    : Dinesh Kumar S
* Class   : 26012B
* Title		: main function(Driver function)
* Description	: This function is used as the driver function for the all the functions
***************************************************************************************************************************************************************/
#include "rbt.h"

/* Reads one integer safely. Returns SUCCESS on a valid number, FAILURE on bad input / EOF. */
static int read_int(int *value)
{
	int ch;
	if(scanf("%d", value) == 1)
	return SUCCESS;

	while((ch = getchar()) != '\n' && ch != EOF);		// throw away the bad input.
	return FAILURE;
}

int main()
{
	/* Declare the pointers */
	data_t data;
	data_t minimum;
	data_t maximum;
	data_t colour;
	data_t operation;
	char option;
	int status;

	emp_node *node = malloc(sizeof(emp_node));
	if(node == NULL)
	return FAILURE;

	intialize_nil(node);
	// if(intialize_nil(node) == SUCCESS)
	// printf("INTIALIZATION SUCCESSFUL\n");
	// else
	// {
	// 	printf("INTIALIZATION FAILURE\n");
	// 	free(node);
	// 	return FAILURE;
	// }

	do
	{
		/* Display the menu */
		printf("1. Insert\n2. Delete\n3. Find Minimum\n4. Delete Minimum\n5. Find Maximum\n6. Delete Maximum\n7. Search.\n8. Print.\n");
		printf("Enter your operation : ");

		/* Read the option for performing the operation */
		if(read_int(&operation) == FAILURE)
		{
			if(feof(stdin))
			break;
			printf("INVALID INPUT. Please enter a number between 1 and 8.\n");
			continue;
		}

		/* Jump to the option entered by the user */
		switch (operation)
		{
			case 1:
				printf("Enter the data to be inserted into the RB Tree: ");
				if(read_int(&data) == FAILURE)
				{
					printf("INVALID INPUT. Please enter an integer.\n");
					break;
				}
				status = insert(data, node);
				if(status == SUCCESS)
				printf("INSERTION COMPLETE SUCCESSFULLY.\n");
				else if(status == DUPLICATE)
				printf("INSERTION FAILED. %d ALREADY EXISTS.\n", data);
				else
				printf("INSERTION FAILED.\n");
				break;
			case 2:
				printf("Enter the data to be deleted from the RB Tree: ");
				if(read_int(&data) == FAILURE)
				{
					printf("INVALID INPUT. Please enter an integer.\n");
					break;
				}
				if(delete(node, data) == SUCCESS)
				printf("DELETION COMPLETE SUCCESSFULLY.\n");
				else
				printf("DELETION FAILED. TREE IS EMPTY OR DATA NOT FOUND.\n");
				break;
			case 3:
				if(find_minimum(node, &minimum, &colour) == SUCCESS)
				{
					printf("Minimum data: %d (", minimum);
					if(colour)
					printf("red)\n");
					else
					printf("black)\n");
				}
				else
				printf("TREE IS EMPTY.\n");
				break;
			case 4:
				if(delete_minimum(node) == SUCCESS)
				printf("MINIMUM VALUE IS DELETED.\n");
				else
				printf("FAILED. TREE IS EMPTY.\n");
				break;
			case 5:
				if(find_maximum(node, &maximum, &colour) == SUCCESS)
				{
					printf("Maximum data: %d (", maximum);
					if(colour)
					printf("red)\n");
					else
					printf("black)\n");
				}
				else
				printf("TREE IS EMPTY.\n");
				break;
			case 6:
				if(delete_maximum(node) == SUCCESS)
				printf("MAXIMUM VALUE IS DELETED.\n");
				else
				printf("FAILED. TREE IS EMPTY.\n");
				break;
			case 7:
				printf("Enter the data to Search : ");
				if(read_int(&data) == FAILURE)
				{
					printf("INVALID INPUT. Please enter an integer.\n");
					break;
				}

				if(search(node,data) == SUCCESS)
				printf("GIVEN DATA IS FOUND.\n");
				else
				printf("GIVEN DATA IS NOT FOUND.\n");
				break;
			case 8:
				if(node->root == node->nil)
				printf("TREE IS EMPTY.");
				else
				print_inorder(node->root);
				printf("\n");
				break;
			default:
				printf("INVALID OPTION. Please enter a number between 1 and 8.\n");
		}

		printf("Want to continue? Press [yY | nN]: ");
		if(scanf(" %c", &option) != 1)		// EOF / bad input -> stop.
		break;
	}while (option == 'y' || option == 'Y');

	return 0;
}
