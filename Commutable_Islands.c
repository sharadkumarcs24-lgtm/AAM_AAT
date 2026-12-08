int Solution::solve(int A, vector<vector<int> > &B) {
    
    sort(B.begin(), B.end(), [](const vector<int>& a, const vector<int>& b) {
        return a[2] < b[2];
    });

    vector<int> parent(A + 1), size(A + 1, 1);

    for (int i = 1; i <= A; i++)
        parent[i] = i;

    int cost = 0, count = 0;

    for (auto &edge : B) {
        int u = edge[0];
        int v = edge[1];

        // Find parents
        while (u != parent[u])
            u = parent[u];

        while (v != parent[v])
            v = parent[v];

        // Avoid cycles
        if (u != v) {
            if (size[u] < size[v])
                swap(u, v);

            parent[v] = u;
            size[u] += size[v];

            cost += edge[2];
            count++;
        }

        if (count == A - 1)
            break;
    }

    return cost;
}