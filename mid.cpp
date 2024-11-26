#include <iostream>
#include <queue>
#include <vector>

int main() {
    int n;
    std::cin >> n;

    int m;
    std::cin >> m;

    std::vector<int> seq(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> seq[i];
    }

    // 大根堆，存较小一半元素
    std::priority_queue<int> pq1;
    // 小根堆，存较大一半元素
    std::priority_queue<int, std::vector<int>, std::greater<int>> pq2;

    // 存储中位数
    std::vector<float> mid(n);

    // 遍历序列，维护堆平衡并计算中位数
    for (int i = 0; i < n; ++i) {
        int num = seq[i];

        if (pq1.empty() || num <= pq1.top()) {
            pq1.push(num);
        } else {
            pq2.push(num);
        }

        if (pq1.size() > pq2.size() + 1) {
            pq2.push(pq1.top());
            pq1.pop();
        } else if (pq2.size() > pq1.size()) {
            pq1.push(pq2.top());
            pq2.pop();
        }

        if ((i + 1) % 2 == 1) {
            mid[i]=pq1.top();
        } else {
            mid[i]=(pq1.top() + pq2.top()) / 2.0;
        }
    }

    // 处理查询并输出中位数
    for (int i = 0; i < m; ++i) {
        int b;
        std::cin >> b;
        std::cout << mid[b] << std::endl;
    }

    return 0;
}