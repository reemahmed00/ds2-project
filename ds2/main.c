/*outlines:
1-load dictionary and tokenize the input[done]
2-after definig the avl tree and rotation functions[ leftrotate rightleftrotate] [done]
3-impelement the insert dunction with all that it needs to maintain the avl invariant[balance factor done]
4-print out the hight and the count of nodes in the avl tree[done waiting to be tested]
5-take the input and search for the word in the avl tree [done]-> 8yrt fiha kant byza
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
#include <ctype.h>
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

int max(int a,int b)
{
    return (a>b?a:b);
}
// get balance factor
int getBalance(struct Avlnode* y)
{
    if (y == NULL)
        return 0;

    return getHeight(y->left) - getHeight(y->right);
}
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
    y->height=max(getHeight(y->left),getHeight(y->right))+1;
    x->height=max(getHeight(x->left),getHeight(x->right))+1;
    //return new node
return x;
}
Avlnode *rotateLeft(Avlnode *n)
{
    if(n==NULL)
    return NULL;
    else if (n->right==NULL)
    return NULL;

    Avlnode *y = n->right;
    Avlnode *t2 = y->left;
    y->left = n;
    n->right = t2;
    n->height = max(getHeight(n->left),getHeight(n->right)) + 1;
    y->height = max(getHeight(y->left),getHeight(y->right)) + 1;

    return y;
}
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

Avlnode *rotateRightLeft(Avlnode*y)
{
    if(y==NULL)
        return NULL;
    else if(y->right==NULL)
        return NULL;
    else
        y->right=rotateRight(y->right);
    return rotateLeft(y);
}

char* findmin(Avlnode *root) //->changed
{  if(root==NULL)
    return NULL;//->Changed
    Avlnode*currentnode=root;
    while(currentnode->left!=NULL)
    {
        currentnode=currentnode->left;
    }
    return (currentnode->word);
}

Avlnode* insert(Avlnode *node, char *word)
{
    if (node == NULL)
        return newnode(word);

    int cmp = strcasecmp(word, node->word);

    if (cmp < 0)
        node->left = insert(node->left, word);
    else if (cmp > 0)
        node->right = insert(node->right, word);
    else
        return node;

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    // Left Left Case
    if (balance > 1 && strcasecmp(word, node->left->word) < 0)
        return rotateRight(node);

    // Right Right Case
    if (balance < -1 && strcasecmp(word, node->right->word) > 0)
        return rotateLeft(node);

    // Left Right Case
    if (balance > 1 && strcasecmp(word, node->left->word) > 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    // Right Left Case
    if (balance < -1 && strcasecmp(word, node->right->word) < 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}
// Find inorder predecessor of a given node (by word)
char* inorderPredecessor(Avlnode *root, char *word) {
    Avlnode *pred = NULL;
    Avlnode *curr = root;

    while (curr != NULL) {
        int cmp = strcasecmp(word, curr->word);
        if (cmp > 0) {
            pred = curr;
            curr = curr->right;
        } else if (cmp < 0)
            curr = curr->left;
        else {
            if (curr->left != NULL) {
                pred = curr->left;
                while (pred->right != NULL)
                    pred = pred->right;
            }
            break;
        }
    }
    return pred ? pred->word : NULL;
}

// Find inorder successor
char* inorderSuccessor(Avlnode *root, char *word) {
    Avlnode *succ = NULL;
    Avlnode *curr = root;

    while (curr != NULL) {
        int cmp = strcasecmp(word, curr->word);
        if (cmp < 0) {
            succ = curr;
            curr = curr->left;
        } else if (cmp > 0) {
            curr = curr->right;
        } else {
            if (curr->right != NULL) {
                succ = curr->right;
                while (succ->left != NULL)
                    succ = succ->left;
            }
            break;
        }
    }
    return succ ? succ->word : NULL;
}
Avlnode* search_with_trace(Avlnode* root, char* word, Avlnode** lastNode)
{
    Avlnode* current = root;
    *lastNode = NULL;

    while(current != NULL)
    {
        *lastNode = current;
        int cmp = strcasecmp(word, current->word);

        if(cmp == 0)
            return current;  // found
        else if(cmp < 0)
            current = current->left;
        else
            current = current->right;
    }
    return NULL;  // not found, lastNode already set to last visited node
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

Avlnode* loadDictionary(char* filename)
{
    FILE *file = fopen(filename, "r");
    if(file == NULL)
    {
        printf("Error opening file\n");
        return NULL;
    }

    Avlnode *root = NULL;
    char word[100];

    while(fgets(word, sizeof(word), file))
    {
        word[strcspn(word, "\n")] = '\0';
        root = insert(root, word);
    }
    fclose(file);
    return root;
}
void spellCheck(Avlnode *dictionary) {
    char sentence[2000];
    char temp[2000];

    printf("Enter a sentence:\n ");
    gets(sentence);
    sentence[strcspn(sentence, "\n")] = '\0';
    strcpy(temp, sentence);
    char *token = strtok(temp, " \t\n.,!?;:()\"");

    while (token != NULL) {
        Avlnode *lastNode = NULL;
        Avlnode *found = search_with_trace(dictionary, token, &lastNode);

        if (found) {
            printf("%s - CORRECT\n", token);
        } else {
            printf("%s - Incorrect,", token);
            if (lastNode) {
                char *pre = inorderPredecessor(dictionary, lastNode->word);
                char *succ = inorderSuccessor(dictionary, lastNode->word);

                printf(" Suggestions: %s %s %s\n", lastNode->word,succ,pre);
            }
        }
        token = strtok(NULL, " \t\n.,!?;:()\"");
    }
}
int main()
{
    Avlnode *Dictionarytree = loadDictionary("dictionary.txt");

    if (Dictionarytree == NULL) {
        printf("Failed to load dictionary. Exiting...\n");
        return 1;
    }

    printf("Dictionary loaded successfully...!\n");
    printf("-------------------------------\n");
    printf("Size : %d\n", countnodes(Dictionarytree));
    printf("-------------------------------\n");
    printf("Height : %d\n", getHeight(Dictionarytree));
    printf("-------------------------------\n");
    spellCheck(Dictionarytree);
    freeavl(Dictionarytree);


    return 0;
}
