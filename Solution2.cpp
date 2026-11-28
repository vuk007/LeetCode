//
// Created by vuk00 on 11/13/2026.
//
#include "ImportsUsed.h"


vector<int> countBits(int n) {
    vector<int> res;
    for(int i = 0 ; i < n + 1; i++) {
        int k = i; int count = 0;
        while (k > 0) {
            if(k & 1 != 0)count++;
            k = k>>1;
        }
        res.push_back(count);
    }
    return res;
}


bool check_symetry(TreeNode* left , TreeNode* right) {
    if ((left == nullptr && right == nullptr)) return true;
    else if((left != nullptr && right == nullptr) || (left == nullptr && right != nullptr))return false;
    else if (left->val != right->val || !check_symetry(left->left , right->right) || !check_symetry(left->right , right->left)) return false;
    return true;
}

bool isSymmetric(TreeNode* root) {
    return check_symetry(root->left , root->right);
}

//----------------------------------------------//

unordered_map<Node* , Node*> visited;
Node* cloneGraph(Node* node) {
    if(node == nullptr)return nullptr;
    Node* new_node = new Node(node->val);
    for (Node* n : node->neighbors) {
        if(visited[n] != nullptr) {
            new_node->neighbors.push_back(visited[n]);
        }else {
            Node* child = new Node(node->val);
            new_node->neighbors.push_back(child);
            visited[n] = child;
        }
    }
    return new_node;
}

vector <pair <int , int>> prev_sums;
int maxProfit(vector<int>& prices) {
    prev_sums = {{prices.size()-1 , 0}};
    for(int i = prices.size()-2 ; i >= 0 ; i--) {
        int curr_sum = 0, curr_price = prices[i];
        curr_sum = max(curr_sum , prices[i+1] - curr_price);
        for(int j = prev_sums.size()-1; j >= 0 ; j--) {
            int next_sum = max(curr_sum + prev_sums[j].second ,  prev_sums[j].second + prices[prev_sums[j].first] - curr_price );
            if(curr_sum == next_sum)break;
            curr_sum = next_sum;
            prev_sums.pop_back();
        }
        if(curr_sum != 0)
            prev_sums.push_back({i , curr_sum + prev_sums.back().second});
    }
    return prev_sums.back().second;
}

//-----------------------------------------------//
int singleNumber(vector<int>& nums) {
    int ones = 0 , twos = 0;
    for (int i = 0 ; i < nums.size() ; i++) {
        ones ^= (nums[i] & ~twos);
        twos ^= (nums[i] &~ones);
    }
    return ones;
}

ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
    if(list1 == nullptr)return list2;
    if(list2 == nullptr)return list1;
    ListNode *curr1 = list1,*temp , *last = nullptr;
    while (list2) {
        if(list2->val <= curr1->val) {
            temp = list2;
            list2 = list2->next;
            temp->next = curr1;
            if(!last){
                list1 = temp;
                last = list1;
            }
            else {
                last->next = temp;
                last = temp;
            }
        }
        else {
            if(curr1->next != nullptr){
                last = curr1;
                curr1 = curr1->next;
            }
            else {
                curr1->next = list2;
                break;
            }
        }
    }
    return list1;
}

string addBinary(string a, string b) {
    char reminder = 0 , curr1 = 0 , curr2 =0;
    string res = "";
    while(a.size() > 0 || b.size() > 0) {
        if(a.size() > 0){curr1 = a.back() - '0'; a.pop_back();}
        if(b.size() > 0){curr2 = b.back() - '0'; b.pop_back();}
        res = (char)(reminder ^ curr1 ^ curr2 + '0') + res;
        if(reminder + curr1 + curr2 >= 2)reminder = 1;
        else reminder = 0;
        curr2 = curr1 = 0;
    }
    if (reminder)return '1' + res;
    return res;
}
