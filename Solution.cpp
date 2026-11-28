//
// Created by vuk00 on 11/5/2026.
//
#include  "ImportsUsed.h"

class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        if(nums.size() == 0)return 0;
        int sum = 0 , curr$sum = 0;
        for (int i = 0 ; i < nums.size() ; i++ ) {
            curr$sum = nums[i]+curr$sum;
            curr$sum = max(nums[i] , curr$sum);
            sum = max(sum , curr$sum);
        }
        return sum;
    }
    int reverse(int x) {
        string result = "";
        string x$string = to_string(x);
        if(x<0) {
            result+="-";
            x$string = x$string.substr(1);
        }
        if(x$string.size() == 1)return x;
        for(int i = x$string.size()-1; i>=0 ; i--) {
            result += x$string[i];
        }
        try {

            return stoi(result);
        }catch (const out_of_range&){return 0;}
    }
    int reverse2 (int x) {
        bool negative = false;
        if (x < 0){
            negative = true;
            x*=-1;
        }
        int res = 0;
        for(int i = 0 ; i < 10 ; i++){
            if(x == 0) break;
            res *=10;
            res += x%10;
            x=x/10;
        }
        if (negative)res *= -1;
        return res;
    }

    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode* curr = head, *con_node = nullptr;
        while (curr) {
            if(n == 0){
                con_node = head;
            }
            n--;
            if(curr -> next == nullptr ){
                if(!con_node)return head->next;
                con_node->next = (con_node->next)->next;
                break;
            }
            curr = curr->next;
            if (con_node){
                con_node = con_node->next;
            }

        }
        return head;
    }
    double myPow(double x, int n) {
        if(x == 0)return 0;
        if(x == 1 || n == 0)return 1;
        double res = 1;int sgn = 1;
        if(n < 0)sgn = -1;
        while(n * sgn != 1) {
            if(n % 2 == 0) {
                n = n/2;
                x*=x;
            }else {
                n-= sgn;
                res *= x;
            }
        }
        res *= x;
        if(sgn == -1) res = 1/res;
        return res;
    }

    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode *res = nullptr , *curr = nullptr;
        int val1 = 0, val2 = 0, carry = 0;
        while (l1 != nullptr || l2 != nullptr) {
            val2 = val1 = 0;
            if(l1) {
                val1 = l1->val;
                l1 = l1->next;
            }
            if(l2) {
                val2 = l2->val;
                l2=l2->next;
            }
            val1 = val1 + val2 + carry;
            carry = 0;
            if(val1 >= 10) {
                carry = 1;
                val1 %= 10;
            }
            if (!curr)
                res = curr = new ListNode(val1);
            else {
                curr->next = new ListNode(val1);
                curr = curr->next;
            }
        }
        if (carry == 1) {
            curr->next = new ListNode(1);

        }
        return res;
    }
    int calculate(string s) {
        long long val = 0;
        int res = 0 , sgn = 1; // 1 plus , -1 minus
        stack<long long> val_stack;
        stack<int> sgn_stack;
        for ( char next : s) {
            if( next == ' ')continue;
            //skip whitespace
            else if( next<='9' && next>='0')val = val*10 + next - '0';
            // if  its digit calculate value
            else if( next == '+') {
                res = res + val * sgn;
                val = 0;
                sgn = 1;
            }
            else if (next == '-') {
                res = res + val*sgn;
                val = 0;
                sgn = -1;
            }
            else if ( next == '(') {
                val_stack.push(res);
                sgn_stack.push(sgn);
                val = 0;
                sgn = 1;
                res = 0;
            }
            else if ( next == ')') {
                res = res + val*sgn;
                res = val_stack.top() + sgn_stack.top() * res;
                val_stack.pop(); sgn_stack.pop();
                val = 0; sgn = 1;
            }
        }
        res = res + val*sgn;
        return  res;
    }
    int calculate2(string s) {
        //adding, mul , div  without brackets
        long long val = 0;
        int op = 1; // mnozenje -> 1 , deljenje -> -1
        int res = 1;
        stack<int> res_stack;
        for ( char next : s) {
            if( next == ' ')continue;
            else if ( next <= '9' && next >='0') {
                val = val*10 + next - '0';
            }
            else if ( next == '*' ) {
                res = op == 1 ? res * val : res / val;
                val = 0;
                op = 1;
            }
            else if ( next == '/') {
                res = op == 1 ? res * val : res / val;
                val = 0;
                op = -1;
            }
            else if ( next == '+') {
                res = op == 1 ? res * val : res / val;
                if(res)res_stack.push(res);
                op = 1;
                res = 1;
                val  = 0;
            } else if (next == '-') {
                res = op == 1 ? res * val : res / val;
                if(res)res_stack.push(res);
                op = 1;
                res = -1;
                val = 0;
            }
        }
        res = op == 1 ? res * val : res / val;
        while (!res_stack.empty()) {
            res += res_stack.top();
            res_stack.pop();
        }
        return res;
    }
    int maxArea(vector<int>& height) {
        int left = 0 ,right=height.size() - 1;
        int res = 0 ;
        int volume , distance = right;
        while ( left < right ) {
            volume = min(height[left] , height[right]) * distance;
            res = res < volume ? volume : res;
            distance--;
            if(height[left] < height[right]) {
                left++;
            }else {
                right--;
            }
        }
        return res;
    }

    string intToRoman(int num) {
        //vector<pair<int,string>>
        map<int , string , std::greater<int>> roman_numbers =
        {
            {1000, "M"}, {900, "CM"},
            {500, "D"}, {400, "CD"},
            {100, "C"},{90, "XC"},
            {50, "L"},   {40, "XL"},
            {10, "X"},   {9, "IX"},
            {5, "V"},    {4, "IV"},
            {1, "I"}
        };
        string res = "";
        for( auto sym  : roman_numbers) {
            while ( sym.first <= num) {
                res += sym.second;
                num -=sym.first;
            }
        }
        return res;
    }

    vector<vector<int>> permute3(vector<int>& nums) {
        vector<vector<int>> res;
        vector<int> curr;
        perms(res,nums,0);
        return res;
    }

    vector<vector<int>> permute2(vector<int>& nums) {
        vector<vector<int>> res;
        if (nums.size() == 1) {
            res.push_back({nums[0]});
            return res;
        }
        vector<int> remaining_nums;
        vector<vector<int>>second;
        for(int i = 0 ; i < nums.size() ; i++) {
            remaining_nums = nums;
            int n = nums[i];
            remaining_nums.erase(remaining_nums.begin()+i);
            second = permute2(remaining_nums);
            for(auto p : second) {
                p.push_back(n);
                res.push_back(p);
            }
        }
        return res;
    }

    void perms (vector<vector<int>>& res , vector<int>& nums , int lvl ) {


        if (lvl == nums.size() - 1) {
            res.push_back(nums);
            return;
        }
        perms(res, nums , lvl+1);
        for (int i = lvl ; i < nums.size() ; i++) {
            if(nums[lvl] != nums[i] ) {
                swap(nums[i] , nums[lvl]);
                perms(res , nums , lvl+1);
                swap(nums[i] , nums[lvl]);
            }

        }
    }

    vector<vector<int>> permuteUnique(vector<int>& nums) {
        vector<vector<int>> res;
        perms(res , nums , 0);
        return res;
    }

    unordered_map<int , string> letters{
                {2,"abc"} , {3,"def"},
                {4,"ghi"} , {5,"jkl"},
                {6,"mno"},{7,"pqrs"},
                {8,"tuv"} , {9,"wxyz"}
    };

    void combination(vector<string>& res , string number , string curr ) {
        if(number.size() == 0) {
            res.push_back(curr);
            return;
        }
        int digit = number.front() - '0';
        number.erase(0,1);
        for( int i = 0 ; i < letters[digit].size() ; i++ ) {
            combination(res , number , curr + letters[digit][i]);
        }
    }

    vector<string> letterCombinations(string digits) {

        int digit;
        vector<string> res ;
        combination(res , digits, "");
        return res;

    }

    bool check_queen_pos(vector<string>&curr , int &lvl , int &position )//true if possible to place queen based on previous rows
    {
        for ( int i = 0 ; i < lvl ; i++ ) {
            // provera da li je u nekom redu odmah iznad kraljica
            if(curr[i][position] == 'Q')return false;

            // provera dijagonalno levo gore i desno gore
            if(position - lvl + i >= 0 && curr [i][position - lvl + i] == 'Q')return false;

            //desno
            if(lvl + position - i >= 0 && curr[i][lvl + position - i] == 'Q') return false;
        }
        return true;
    }

    void QueenBacktrack(vector<vector<string>>&res , vector<string>& curr , int lvl) {

        if(lvl == curr.size()) {
            res.push_back(curr);
            return;
        }
        for(int i = 0 ; i < curr.size() ; i++) {
            if(check_queen_pos(curr , lvl , i)) {
                curr[lvl][i] = 'Q';
                QueenBacktrack(res,curr,lvl+1);
                curr[lvl][i] = '.';
            }
        }
    }
    vector<vector<string>> solveNQueens(int n) {

        vector<vector<string>>res {};
        vector<string> curr (n, string(n, '.'));
        QueenBacktrack(res , curr , 0);
        return res;

    }

    int countStaircase(vector<int>& nums) {
        int res = nums.size();
        vector<unordered_map<int , int >::iterator>order;
        unordered_map<int,int>freq;
        for (int n : nums) {
            if(freq[n] == 0) {
                order.push_back(freq.find(n));
            }
            freq[n] = freq[n] + 1;
        }
        int k = 0;

        return res;
    }
    int strStr(string haystack, string needle) {
        int curr = 0;
        for(int i = 0 ; i < haystack.size() ; i ++ ) {
            while (curr < needle.size() && curr + i < haystack.size()) {
                if(haystack[i + curr] == needle[curr]) {
                    curr++;
                    if(curr == needle.size())return i;
                }
                else{curr = 0; break;}
            }
        }
        return -1;
    }

    bool isValid(string s) {
        stack<char> oppend_brackets;
        for (char& c : s) {
            switch (c) {
                case '(':case '[':case'{': {
                    oppend_brackets.push(c);
                    break;
                }
                case ')': {
                    if(oppend_brackets.top() != '(')return false;
                    oppend_brackets.pop();
                    break;
                }
                case ']': {
                    if(oppend_brackets.top() != '[')return false;
                    oppend_brackets.pop();
                    break;
                }
                case '}': {
                    if(oppend_brackets.top() != '{')return false;
                    break;
                }
            }
        }
        return oppend_brackets.empty();
    }

    int longestValidParentheses(string s) {
        int res = 0 , curr = 0;
        stack<pair<char , int>> bracket_stack;
        for( char c : s ) {
            if( c == '(') {
                bracket_stack.push({c , curr});
                curr = 0;
            }else {
                if(!bracket_stack.empty()) {
                    curr += 2 + bracket_stack.top().second;
                    bracket_stack.pop();
                    if(curr > res)res = curr;
                }
                else curr = 0;
            }
        }
        if(curr > res)res = curr;
        return res;
    }


    // to do leetcode multiplystrings question 43
    string multiply(string num1, string num2) {
        if(num1 == "0" || num2 == "0")return 0;
        else if (num1 == "1")return num2;
        else if (num2 == "1")return num1;

        string res = "";
        for (int i = 0 ; i < num1.size() ; i++) {
            int digit1 = num1[i] - '0';
            for(int j = 0 ; j < num2.size() ; j++) {
                int digit2 = num2[j] - '0';
                digit2 *= digit1;
                int reminder = digit2/10;
            }
        }
    }

    int numDecodings(string s) {
        int val = 1 , val1 = 1, val2 = 1;
        if ( s[0] == '0') return 0;
        if(s.size() == 1)return 1;
        for (int i = 1 ; i < s.size() ; i++) {
            int digit = s[i] - '0';
            if (digit == 0)
                {
                    if (s[i-1] - '0' >=3)return 0;
                    break;
                }
            else {
                if((s[i-1] == '2' && digit < 7) || s[i-1] == '1') val+=val2;
            }
            val2 = val1;
            val1 = val;
        }
        return val;
    }

    int climbStairs2(int n) {
        if (n == 1) return 1;
        else if (n == 2)  return 2;
        else return (climbStairs(n-1) + climbStairs(n-2));
    }
    int climbStairs(int n) {
        if (n == 1) return 1;
        else if (n == 2)  return 2;
        vector<long long>memory = {1,2};
        for(int i = 0 ; i < n-2 ; i++) {
            memory[i%2] = memory[i%2] + memory[(i+1)%2];
        }
        return memory[n%2];
    }

    vector<vector<int>> generate(int numRows) {

        if (numRows == 1) return {{1}};
        if(numRows == 2) return {{1} ,{1,1} };

        vector<vector<int>>res = {{1} ,{1,1}};
        for (int row = 2 ; row < numRows  ; row++) {
            vector<int>new_row {1};
            for(int j = 0 ; j < row-1 ; j++ ) {
                new_row.push_back(res[row-1][j] + res[row-1][j+1]);
            }
            new_row.push_back(1);
            res.push_back(new_row);
        }
        return res;
    }

    vector<int> getRow(int rowIndex) {
        if(rowIndex == 1) return {1};
        if(rowIndex == 2) return {1,1};

        vector<int>res = {1,1};
        for (int row = 2 ; row < rowIndex  ; row++) {
            vector<int>new_row {1};
            for(int j = 0 ; j < row-1 ; j++ ) {
                new_row.push_back(res[j] + res[j+1]);
            }
            new_row.push_back(1);
            res = new_row;
        }
        return res;
    }
};
