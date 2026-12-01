#include <iostream>
#include <string>
using namespace std;

struct Folder
{
    string name;          // Stores the folder name
    Folder *left, *right; // Stores the addresses of the left and right subfolders
};

// Creates a new folder node in dynamic memory
Folder* createFolder(string name)
{
    Folder* newFolder = new Folder; // Allocates memory for a new folder node
    newFolder->name = name;         // Assigns the folder name
    newFolder->left = NULL;         // Initially has no left subfolder
    newFolder->right = NULL;        // Initially has no right subfolder
    return newFolder;
}

// Traverses and prints folders in Preorder (Root -> Left -> Right)
void preorder(Folder* root)
{
    if (root == NULL)
        return;

    cout << root->name << " ";
    preorder(root->left);
    preorder(root->right);
}

// Recursively searches for a folder by name and returns true if found
bool searchFolder(Folder* root, string key)
{
    if (root == NULL)
        return false;

    if (root->name == key)
        return true;

    // Search left subtree; if found, short-circuits and skips right subtree
    return searchFolder(root->left, key) || searchFolder(root->right, key);
}

int main()
{
    // Build the folder hierarchy
    Folder* root = createFolder("Main");
    root->left = createFolder("Documents");
    root->right = createFolder("Pictures");
    root->left->left = createFolder("Assignments");
    root->left->right = createFolder("Notes");

    cout << "Folder Structure: ";
    preorder(root);

    // Search for an existing folder
    cout << "\n\nSearching for Notes: ";
    if (searchFolder(root, "Notes"))
        cout << "Folder found!";
    else
        cout << "Folder not found!";

    // Search for a non-existent folder
    cout << "\nSearching for Downloads: ";
    if (searchFolder(root, "Downloads"))
        cout << "Folder found!";
    else
        cout << "Folder not found!";

    return 0;
}
