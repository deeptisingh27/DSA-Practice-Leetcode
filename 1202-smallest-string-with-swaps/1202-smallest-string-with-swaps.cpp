class DSU {
public:
    vector<int> parent;
    vector<int> rank;

    DSU(int n) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0); // parent[i] = i
        rank.assign(n, 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // Path compression
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX != rootY) {
            // Union by rank
            if (rank[rootX] < rank[rootY]) {
                parent[rootX] = rootY;
            } else if (rank[rootX] > rank[rootY]) {
                parent[rootY] = rootX;
            } else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
        }
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        DSU dsu(n);

        // 1. Build connected components
        for (const auto& p : pairs) {
            dsu.unite(p[0], p[1]);
        }

        // 2. Group indices by their root parent
        unordered_map<int, vector<int>> components;
        for (int i = 0; i < n; ++i) {
            components[dsu.find(i)].push_back(i);
        }

        // 3. Sort characters within each component and reassign
        for (auto& [root, indices] : components) {
            string chars = "";
            for (int idx : indices) {
                chars += s[idx];
            }

            // Note: `indices` is already sorted because we iterated i from 0 to n-1
            sort(chars.begin(), chars.end());

            for (int i = 0; i < indices.size(); ++i) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};