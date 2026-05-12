#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//still needs so much work to be done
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
