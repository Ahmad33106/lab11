#include <iostream>
using namespace std;

// node structure
struct node
{
    int data;
    node* left;
    node* right;
    int height;
};

// get height
int getHeight(node* n)
{
    if (n == NULL)
        return 0;
    return n->height;
}

// max value
int maxVal(int a, int b)
{
    if (a > b)
        return a;
    return b;
}

// create new node
node* createNode(int val)
{
    node* n = new node;
    n->data = val;
    n->left = NULL;
    n->right = NULL;
    n->height = 1;
    return n;
}

// right rotation
node* rightRotate(node* y)
{
    node* x = y->left;
    node* t2 = x->right;

    x->right = y;
    y->left = t2;

    y->height = maxVal(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = maxVal(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

// left rotation
node* leftRotate(node* x)
{
    node* y = x->right;
    node* t2 = y->left;

    y->left = x;
    x->right = t2;

    x->height = maxVal(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = maxVal(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

// balance factor
int getBalance(node* n)
{
    if (n == NULL)
        return 0;
    return getHeight(n->left) - getHeight(n->right);
}

// insert node
node* insertNode(node* root, int val)
{
    if (root == NULL)
        return createNode(val);

    if (val < root->data)
        root->left = insertNode(root->left, val);
    else if (val > root->data)
        root->right = insertNode(root->right, val);
    else
        return root; // duplicate not allowed

    root->height = 1 + maxVal(getHeight(root->left), getHeight(root->right));

    int balance = getBalance(root);

    // LL case
    if (balance > 1 && val < root->left->data)
        return rightRotate(root);

    // RR case
    if (balance < -1 && val > root->right->data)
        return leftRotate(root);

    // LR case
    if (balance > 1 && val > root->left->data)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL case
    if (balance < -1 && val < root->right->data)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// inorder traversal
void inorder(node* root)
{
    if (root != NULL)
    {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

// main function
int main()
{
    node* root = NULL;
    int choice, value;

    while (true)
    {
        cout << endl;
        cout << "1. Insert node" << endl;
        cout << "2. Display inorder traversal" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            cout << "Enter value: ";
            cin >> value;
            root = insertNode(root, value);
        }
        else if (choice == 2)
        {
            if (root == NULL)
                cout << "Tree is empty" << endl;
            else
            {
                cout << "Inorder traversal: ";
                inorder(root);
                cout << endl;
            }
        }
        else if (choice == 3)
        {
            break;
        }
        else
        {
            cout << "Invalid choice" << endl;
        }
    }

    return 0;
}
