class Solution {
public:
    unordered_map<int, int> mp;
    int idx;

    TreeNode* solve(vector<int>& postorder, int l, int r) {
        if (l > r) return nullptr;

        int val = postorder[idx--];
        TreeNode* root = new TreeNode(val);

        int pos = mp[val];

        root->right = solve(postorder, pos + 1, r);
        root->left = solve(postorder, l, pos - 1);

        return root;
    }

    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        for (int i = 0; i < inorder.size(); i++) {
            mp[inorder[i]] = i;
        }

        idx = postorder.size() - 1;

        return solve(postorder, 0, inorder.size() - 1);
    }
};