

static int find(int* parent, int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

static void unite(int* parent, int a, int b) {
    int ra = find(parent, a);
    int rb = find(parent, b);
    if (ra != rb) {
        parent[rb] = ra;
    }
}

static int cmpChar(const void* a, const void* b) {
    return (*(const char*)a) - (*(const char*)b);
}

char* smallestStringWithSwaps(char* s, int** pairs, int pairsSize, int* pairsColSize) {
    int n = (int)strlen(s);
    int* parent = (int*)malloc((size_t)n * sizeof(int));
    for (int i = 0; i < n; i++) parent[i] = i;

    for (int i = 0; i < pairsSize; i++) {
        unite(parent, pairs[i][0], pairs[i][1]);
    }

    // Count sizes of each component
    int* count = (int*)calloc((size_t)n, sizeof(int));
    for (int i = 0; i < n; i++) {
        count[find(parent, i)]++;
    }

    // Allocate character buckets per component root
    char** buckets = (char**)calloc((size_t)n, sizeof(char*));
    int* pos = (int*)calloc((size_t)n, sizeof(int));
    for (int i = 0; i < n; i++) {
        if (count[i] > 0) {
            buckets[i] = (char*)malloc((size_t)count[i] * sizeof(char));
        }
    }

    for (int i = 0; i < n; i++) {
        int r = find(parent, i);
        buckets[r][pos[r]++] = s[i];
    }

    // Sort each component's characters
    for (int i = 0; i < n; i++) {
        if (count[i] > 1) {
            qsort(buckets[i], (size_t)count[i], sizeof(char), cmpChar);
        }
        pos[i] = 0; // Reuse pos as read pointer
    }

    char* res = (char*)malloc((size_t)(n + 1) * sizeof(char));
    for (int i = 0; i < n; i++) {
        int r = find(parent, i);
        res[i] = buckets[r][pos[r]++];
    }
    res[n] = '\0';

    for (int i = 0; i < n; i++) free(buckets[i]);
    free(buckets);
    free(pos);
    free(count);
    free(parent);
    return res;
}