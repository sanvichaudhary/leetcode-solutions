
class Solution {
public:
    TreeNode* sortedListToBST(ListNode* head) {
        if (!head) return NULL;

        vector<int> v;

        while (head) {
            v.push_back(head->val);
            head = head->next;
        }

        return solve(v, 0, v.size() - 1);
    }

    TreeNode* solve(vector<int>& v, int l, int r) {
        if (l > r) return NULL;

        int mid = l + (r - l) / 2;

        TreeNode* root = new TreeNode(v[mid]);

        root->left = solve(v, l, mid - 1);
        root->right = solve(v, mid + 1, r);

        return root;
    }
};
