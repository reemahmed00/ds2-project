
/*outlines:
1-load dictionary and tokenize the input
2-after definig the avl tree and rotation functions
3-impelement the insert dunction with all that it needs to maintain the avl invariant
4-print out the hight and the count of nodes in the avl tree
5-take the input and search for the word in the avl tree 
(a) If the word exists, you will print that the word is correct.
(b) If the word does not exist, you will print three suggestions for
the correct word:
A. The word in the last node you reached before declaring that the
word does not exist.
B. The word in the inorder predecessor of that node in Part A.
C. The word in the inorder successor of that node in Part A 
6-free the avl tree and all the memory used by the program before exiting.
and we're done i guess
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Avlnode
{
    char word[100];
    struct Avlnode *left;
    struct Avlnode *right;
    int height;
} Avlnode;
int getHeight(Avlnode *n)
{
    if (n == NULL)
        return 0;
    return n->height;
}
Avlnode *newnode(char *word)
{
    Avlnode *node = (Avlnode *)malloc(sizeof(Avlnode));
    strcpy(node->word, word);
    node->left = NULL;
    node->right = NULL;
    node->height = 1; // added as leaf node
    return node;
}
// int max(
// get balance factor
Avlnode *rotateRight(Avlnode *y)
{  
    if(y==NULL)
    return NULL;
    else if (y->left==NULL)
    return NULL;

    Avlnode *x = y->left;
    Avlnode *T2 = x->right;
    //perform el rotation
    x->right = y;
    y->left = T2;
    //update el heights
    y->height=max(getHeight(y->left),getheight(y->right))+1;
    x->height=max(getHeight(x->left),getheight(x->right))+1;
    //return new node 
return x;
}
//needs rotate left to be implemented first
Avlnode *rotateLeftRight(Avlnode*y) //double rotation LR
{  
    if(y==NULL)
    return NULL;
    else if (y->left==NULL)
     return NULL;
      //left rotation on left child
     y->left=rotateLeft(y->left);
    //right rotation on unbalanced node
     return rotateRight(y);

}

//the rotaterightleft for RL case
int findmin(Avlnode *root)
{  if(root==NULL)
    return -1;
    Avlnode*currentnode=root;
    while(currentnode->left!=NULL)
    {
        currentnode=currentnode->left;
    }
    return currentnode->word;
}
int countnodes(Avlnode*root)
{

}
void freeavl(Avlnode*root)
{

}

//search and ui functions



int main()
{
    printf("Data Structures Project\n");
    return 0;
}
