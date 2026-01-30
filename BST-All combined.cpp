#include<iostream>
using namespace std;

class STD {
    int id;
    string name;
    int cetScore;
    bool admission_status;
    STD *left, *right;

public:
    void create();
    void add();
    void insert(STD *root, STD *next);
    void display(STD *root);
    bool search(STD *root, int key);
    int height(STD *root);
    void toppers(STD *root);          // renamed
    void display_3toppers(STD *root);
    void iit(STD *root);
    void noniit(STD *root);
    int totalStud(STD *root);
    void lowestScore(STD *root);      // renamed
} b, *root = NULL, *st[20];

void STD::create() {
    root = new STD;
    root->id = 0;
    root->name = "reserved";
    root->cetScore = 90;
    root->admission_status = 0;
    root->left = root->right = NULL;
}

void STD::add() {
    STD *next;
    int choice;
    do {
        next = new STD;
        cout << "Enter the student id: ";
        cin >> next->id;
        cout << "Enter the name: ";
        cin >> next->name;
        cout << "Enter the CET score: ";
        cin >> next->cetScore;

        next->admission_status = (next->cetScore >= 90);
        next->left = next->right = NULL;

        insert(root, next);

        cout << "Want to add one more student (1/0): ";
        cin >> choice;
    } while (choice == 1);
}

void STD::insert(STD *root, STD *next) {
    if (root->cetScore < next->cetScore) {
        if (root->right == NULL)
            root->right = next;
        else
            insert(root->right, next);
    } else {
        if (root->left == NULL)
            root->left = next;
        else
            insert(root->left, next);
    }
}

void STD::display(STD *root) {
    STD *temp = root;
    int top = -1;

    do {
        while (temp != NULL) {
            st[++top] = temp;
            temp = temp->left;
        }
        if (top != -1) {
            temp = st[top--];
            cout << temp->id << "\t" << temp->name << "\t"
                 << temp->cetScore << "\t" << temp->admission_status << endl;
        }
        temp = temp->right;
    } while (temp != NULL || top != -1);
}

bool STD::search(STD *root, int key) {
    if (root == NULL) return false;

    if (root->id == key) {
        cout << "\nid\tname\tcetScore\tadmission status\n";
        cout << root->id << "\t" << root->name << "\t"
             << root->cetScore << "\t" << root->admission_status << endl;
        return true;
    }
    return search(root->left, key) || search(root->right, key);
}

int STD::height(STD *root) {
    if (root == NULL) return -1;
    return 1 + max(height(root->left), height(root->right));
}

/* Highest score student */
void STD::toppers(STD *root) {
    if (root == NULL) return;

    STD *temp = root;
    while (temp->right != NULL)
        temp = temp->right;

    cout << "\nid\tname\tcetScore\tadmission status\n";
    cout << temp->id << "\t" << temp->name << "\t"
         << temp->cetScore << "\t" << temp->admission_status << endl;
}

void STD::display_3toppers(STD *root) {
    STD *temp = root;
    int top = -1, count = 0;

    do {
        while (temp != NULL) {
            st[++top] = temp;
            temp = temp->right;
        }
        if (top != -1) {
            temp = st[top--];
            if (count < 3 && temp->cetScore != 90) {
                cout << temp->id << "\t" << temp->name << "\t"
                     << temp->cetScore << "\t" << temp->admission_status << endl;
                count++;
            }
        }
        temp = temp->left;
    } while ((temp != NULL || top != -1) && count < 3);
}

void STD::iit(STD *root) {
    if (root == NULL) return;
    iit(root->left);
    if (root->admission_status == 1)
        cout << root->id << "\t" << root->name << "\t"
             << root->cetScore << "\t" << root->admission_status << endl;
    iit(root->right);
}

void STD::noniit(STD *root) {
    if (root == NULL) return;
    noniit(root->left);
    if (root->admission_status == 0 && root->cetScore != 90)
        cout << root->id << "\t" << root->name << "\t"
             << root->cetScore << "\t" << root->admission_status << endl;
    noniit(root->right);
}

int STD::totalStud(STD *root) {
    if (root == NULL) return 0;
    return 1 + totalStud(root->left) + totalStud(root->right);
}

/* Lowest score student */
void STD::lowestScore(STD *root) {
    if (root == NULL) return;

    STD *temp = root;
    while (temp->left != NULL)
        temp = temp->left;

    cout << "\nid\tname\tcetScore\tadmission status\n";
    cout << temp->id << "\t" << temp->name << "\t"
         << temp->cetScore << "\t" << temp->admission_status << endl;
}

int main() {
    int choice;
    while (1) {
        cout << "\n1.create\n2.add\n3.display\n4.search\n5.height\n"
             << "6.toppers\n7.display three toppers\n8.lowest score\n"
             << "9.iit students\n10.non iit students\n11.total students\n12.exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1: b.create(); break;
        case 2: b.add(); break;
        case 3:
            cout << "\nid\tname\tcetScore\tadmission status\n";
            b.display(root); break;
        case 4: {
            int k;
            cout << "Enter student id to search: ";
            cin >> k;
            if (!b.search(root, k))
                cout << "Student not found\n";
            break;
        }
        case 5:
            cout << "Height of tree: " << b.height(root) << endl; break;
        case 6:
            cout << "Topper details:\n";
            b.toppers(root); break;
        case 7:
            cout << "\nid\tname\tcetScore\tadmission status\n";
            b.display_3toppers(root); break;
        case 8:
            cout << "Lowest score student:\n";
            b.lowestScore(root); break;
        case 9:
            cout << "IIT students:\n";
            b.iit(root); break;
        case 10:
            cout << "Non-IIT students:\n";
            b.noniit(root); break;
        case 11:
            cout << "Total students: " << b.totalStud(root) - 1 << endl; break;
        case 12:
            cout << "Exiting program...\n";
            return 0;
        default:
            cout << "Invalid choice\n";
        }
    }
}

