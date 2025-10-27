#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct Node{
     char value[256];
     struct Node *left, *right;
}Node;

Node* createNode(char *val){
     Node* newNode = (Node *)malloc(sizeof(Node));
     if(newNode==NULL) return NULL;
     
     strcpy(newNode->value, val);
     newNode->left = newNode->right = NULL;
     return newNode;
}

void prefix(Node *root){
     if(root==NULL) return;
     prefix(root->left);
     prefix(root->right);
     printf("%s ", root->value);
}

int expEvaluator(Node* root){
     if(root==NULL) return 0;

     if(root->left==NULL && root->right==NULL)
     {
          return atoi(root->value);
     }

     int leftValue = expEvaluator(root->left);
     int rightValue = expEvaluator(root->right);
     char *ch = root->value;
     int result = 0;
     if(strcmp(ch, "+")==0)
     {
          result = leftValue + rightValue;
     }
     else if(strcmp(ch, "-")==0)
     {
          result = leftValue - rightValue;
     }
     else if(strcmp(ch, "*")==0)
     {
          result = leftValue*rightValue;
     }
     else if(strcmp(ch, "/")==0)
     {
          result = leftValue/rightValue;
     }
     return result;
}


int main(){
     //(9+8) * (5-3)
     Node *root = createNode("*");
     root->left = createNode("+");
     root->left->left = createNode("9");
     root->left->right = createNode("8");

     root->right = createNode("-");
     root->right->left = createNode("5");
     root->right->right = createNode("3");

     printf("prefix: ");
     prefix(root);

     printf("\n");
     printf("Evalutation result: %d\n", expEvaluator(root));
     return 0;
}