#include <numeric>

#include "Solution.cpp"
#include "Solution2.cpp"

void printList(ListNode* head);

void printVector(vector<vector<int>> vec) {
    for (const auto& row : vec) {
        for (const auto& str : row) {
            cout << str << " \n";
        }
        cout << "==================\n";
    }
}

int main() {
    cout<< addBinary("11","1");
    return 0;
}


void printList(ListNode* head) {
    ListNode* current = head;

    while (current != nullptr) {
        cout << current->val;

        if (current->next != nullptr)
            cout << " -> ";

        current = current->next;
    }

    cout << endl;
}