
/*outlines:
1-load dictionary and tokenize the input[lsa]
2-after definig the avl tree and rotation functions[fadel leftrotate rightleftrotate]
3-impelement the insert dunction with all that it needs to maintain the avl invariant[done bs lsa balance factor not done yet]
4-print out the hight and the count of nodes in the avl tree[done waiting to be tested]
5-take the input and search for the word in the avl tree [done]
(a) If the word exists, you will print that the word is correct.[done]
(b) If the word does not exist, you will print three suggestions for
the correct word:
A. The word in the last node you reached before declaring that the
word does not exist.[done]
B. The word in the inorder predecessor of that node in Part A.[notdone yet]
C. The word in the inorder successor of that node in Part A [not done yet]
6-free the avl tree and all the memory used by the program before exiting.[lsa]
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
//int findmax(Avlnode *root)
int findmin(Avlnode *root)
{  if(root==NULL)
    return -1;
    Avlnode*currentnode=root;
    while(currentnode->left!=NULL)
    {
        currentnode=currentnode->left;
    }
    return (currentnode->word);
}

Avlnode* insert(Avlnode*node,char*word) // word by word 
{  if(node==NULL)
    {
     return newnode(word);
      
    }
    else if(strcasecmp(word,(node->word))<0)
    {
         node->left=insert(node->left,word);
    }else if(strcasecmp(word,(node->word))>0)
    {
         node->right=insert(node->right,word);
    }
    return node;
    // update el height 
    node->height=1+max(getHeight(node->left),getHeight(node->right));
    int balance=getBalance(node);
    //check for unbalance and do the rotations
    //left left
    if(balance>1 && strcasecmp(word,node->left->word)<0)
     return rotateRight(node);
    //right right
    if(balance<-1 && strcasecmp(word,node->right->word)>0)
     return rotateLeft(node);
    //left right
    if(balance>1 && strcasecmp(word,node->left->word)>0)
     return rotateLeftRight(node);
    //right left
    if(balance<-1 && strcasecmp(word,node->right->word)<0)
     return rotateRightLeft(node);

}
Avlnode* search_with_trace(Avlnode*root,char*word) // will use it to get seggestions (a)
{ 
   Avlnode*current=root;
   Avlnode*lastnode=NULL;
    while(current!=NULL) //loop till find the word
    {
        lastnode=current;
        int cmp=strcasecmp(word,current->word);
        if(cmp==0)
        return current; //found
        else if(cmp<0)
        current=current->left;
        else
        current=current->right;
    }
    return lastnode;
}
int countnodes(Avlnode*root)
{
    if(root==NULL)
    return 0;
    return 1+countnodes(root->left)+countnodes(root->right);
}
void freeavl(Avlnode*root)
{
    if(root==NULL)
    return;
    freeavl(root->left);
    freeavl(root->right);
    free(root);
}

Avlnode* loadDictionary(const char*filename)
{ FILE*file=fopen(filename,"r");
    if(file==NULL)
    {
        printf("Error opening file\n");
        return NULL;
    }
    Avlnode*root=NULL;
    char word[100];
    while(fgets(word,100,file))
    {   
         word[strcspn(word, "\n")] = '\0'; //remove new line character
        root=insert(root,word);
    }
    fclose(file);
    return root;
}




int main()
{printf("Loading dictionary...\n");
    //call load function pu it in a tree 
Avlnode*Dictionarytree=loadDictionary("dictionary.txt");
    if(Dictionarytree==NULL)
    {
        printf("Failed to load dictionary\n");
        return 1;
    }
    printf("Dictionary loaded successfully.\n");
    printf("-------------------------------\n");
    printf("Height : %d\n", getHeight(Dictionarytree));
    printf("Size : %d\n", countnodes(Dictionarytree));



    return 0;
}
