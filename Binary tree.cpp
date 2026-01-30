#include <iostream>
#include <string>
using namespace std;

#define MAX 100


struct Stack {
    int top;
    struct Student* arr[MAX];
};

Stack st;

void initStack() {
    st.top = -1;
}

int isEmpty() {
    return st.top == -1;
}

void push(Student* node) {
    if (st.top < MAX - 1)
        st.arr[++st.top] = node;
}

Student* pop() {
    if (!isEmpty())
        return st.arr[st.top--];
    return NULL;
}
// ========================================================

// ================= BST NODE =============================
struct Student {
    int seatNo;
    string name;
    int cetScore;
    string admission;
    Student* left;
    Student* right;
};
// ========================================================

class BST {
public:
    Student* root;

    BST() {
        root = NULL;
    }

    Student* createNode(int seatNo, string name, int cetScore, string admission) {
        Student* temp = new Student();
        temp->seatNo = seatNo;
        temp->name = name;
        temp->cetScore = cetScore;
        temp->admission = admission;
        temp->left = temp->right = NULL;
        return temp;
    }

    Student* insert(Student* node, int seatNo, string name, int cetScore, string admission) {
        if (node == NULL)
            return createNode(seatNo, name, cetScore, admission);

        if (cetScore < node->cetScore)
            node->left = insert(node->left, seatNo, name, cetScore, admission);
        else
            node->right = insert(node->right, seatNo, name, cetScore, admission);

        return node;
    }

    void addStudent() {
        int seatNo, cetScore;
        string name, admission;

        cout << "Enter Seat Number: ";
        cin >> seatNo;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter CET Score: ";
        cin >> cetScore;

        // Automatic admission logic
        if (cetScore > 85)
            admission = "IIT";
        else
            admission = "Non-IIT";

        root = insert(root, seatNo, name, cetScore, admission);
    }

    // ========== INORDER USING CUSTOM STACK ==========
    void displayAll() {
        initStack();
        Student* curr = root;

        cout << "\nSeatNo  Name  Score  Admission\n";

        while (curr != NULL || !isEmpty()) {
            while (curr != NULL) {
                push(curr);
                curr = curr->left;
            }

            curr = pop();
            cout << curr->seatNo << "  "
                 << curr->name << "  "
                 << curr->cetScore << "  "
                 << curr->admission << endl;

            curr = curr->right;
        }
    }

    // Count students (recursive allowed)
    int count(Student* node) {
        if (node == NULL)
            return 0;
        return 1 + count(node->left) + count(node->right);
    }

    void totalStudents() {
        cout << "Total Students: " << count(root) << endl;
    }

    // Topper
    void topper() {
        Student* curr = root;
        while (curr->right != NULL)
            curr = curr->right;

        cout << "\nTopper Student:\n";
        cout << curr->seatNo << " "
             << curr->name << " "
             << curr->cetScore << " "
             << curr->admission << endl;
    }


    // Lowest scorer
    void lowestScorer() {
        Student* curr = root;
        while (curr->left != NULL)
            curr = curr->left;

        cout << "\nLowest Scorer:\n";
        cout << curr->seatNo << " "
             << curr->name << " "
             << curr->cetScore << endl;
    }
};

int main() {
    BST bst;
    int choice;

    do {
        cout << "\n----- MENU -----\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Total Students\n";
        cout << "4. Display Topper\n";
        cout << "5. Display Lowest Scorer\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: bst.addStudent(); break;
        case 2: bst.displayAll(); break;
        case 3: bst.totalStudents(); break;
        case 4: bst.topper(); break;
        case 5: bst.lowestScorer(); break;
        }
    } while (choice != 0);

    return 0;
}
