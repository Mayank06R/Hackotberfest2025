class Solution {
public:
    struct Cell {
        int height;
        int row;
        int col;
        bool operator>(const Cell& other) const {
            return height > other.height;
        }
    };

    int trapRainWater(vector<vector<int>>& heightMap) {
        int rows = heightMap.size();
        int cols = heightMap[0].size();

        if (rows <= 2 || cols <= 2) return 0;

        priority_queue<Cell, vector<Cell>, greater<>> minHeap;

        for (int r = 0; r < rows; r++) {
            for (int c : {0, cols - 1}) {
                minHeap.push({heightMap[r][c], r, c});
                heightMap[r][c] = -1;
            }
        }
        for (int c = 0; c < cols; c++) {
            for (int r : {0, rows - 1}) {
                if (heightMap[r][c] != -1) { 
                    minHeap.push({heightMap[r][c], r, c});
                    heightMap[r][c] = -1;
                }
            }
        }

        int totalWater = 0;
        int directions[4][2] = {{0,1}, {1,0}, {0,-1}, {-1,0}};

        while (!minHeap.empty()) {
            auto [currHeight, row, col] = minHeap.top();
            minHeap.pop();

            for (auto& dir : directions) {
                int newRow = row + dir[0];
                int newCol = col + dir[1];

                if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols && heightMap[newRow][newCol] != -1) {
                    totalWater += max(0, currHeight - heightMap[newRow][newCol]);
                    minHeap.push({max(currHeight, heightMap[newRow][newCol]), newRow, newCol});
                    heightMap[newRow][newCol] = -1; 
                }
            }
        }

        return totalWater;
    }
};
