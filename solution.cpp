#include <iostream>
#include <cstdio>

using namespace std;

const int MAXN = 500005;

struct MinHeap {
    int arr[MAXN];
    int cnt;

    MinHeap() {
        cnt = 0;
    }

    void push(int x) {
        arr[++cnt] = x;
        int i = cnt;
        while (i > 1) {
            int j = i >> 1;
            if (arr[j] > arr[i]) {
                int tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
                i = j;
            } else {
                break;
            }
        }
    }

    void pop() {
        if (cnt == 0) return;
        arr[1] = arr[cnt--];
        int i = 1;
        while (true) {
            int smallest = i;
            int left = i << 1;
            int right = (i << 1) | 1;

            if (left <= cnt && arr[left] < arr[smallest]) {
                smallest = left;
            }
            if (right <= cnt && arr[right] < arr[smallest]) {
                smallest = right;
            }

            if (smallest != i) {
                int tmp = arr[i];
                arr[i] = arr[smallest];
                arr[smallest] = tmp;
                i = smallest;
            } else {
                break;
            }
        }
    }

    int top() {
        return arr[1];
    }

    bool empty() {
        return cnt == 0;
    }

    void remove(int x) {
        int pos = -1;
        for (int i = 1; i <= cnt; i++) {
            if (arr[i] == x) {
                pos = i;
                break;
            }
        }
        if (pos == -1) return;

        arr[pos] = arr[cnt--];

        while (pos > 1) {
            int j = pos >> 1;
            if (arr[j] > arr[pos]) {
                int tmp = arr[pos];
                arr[pos] = arr[j];
                arr[j] = tmp;
                pos = j;
            } else {
                break;
            }
        }

        while (true) {
            int smallest = pos;
            int left = pos << 1;
            int right = (pos << 1) | 1;

            if (left <= cnt && arr[left] < arr[smallest]) {
                smallest = left;
            }
            if (right <= cnt && arr[right] < arr[smallest]) {
                smallest = right;
            }

            if (smallest != pos) {
                int tmp = arr[pos];
                arr[pos] = arr[smallest];
                arr[smallest] = tmp;
                pos = smallest;
            } else {
                break;
            }
        }
    }
};

struct MaxHeap {
    int arr[MAXN];
    int cnt;

    MaxHeap() {
        cnt = 0;
    }

    void push(int x) {
        arr[++cnt] = x;
        int i = cnt;
        while (i > 1) {
            int j = i >> 1;
            if (arr[j] < arr[i]) {
                int tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
                i = j;
            } else {
                break;
            }
        }
    }

    void pop() {
        if (cnt == 0) return;
        arr[1] = arr[cnt--];
        int i = 1;
        while (true) {
            int largest = i;
            int left = i << 1;
            int right = (i << 1) | 1;

            if (left <= cnt && arr[left] > arr[largest]) {
                largest = left;
            }
            if (right <= cnt && arr[right] > arr[largest]) {
                largest = right;
            }

            if (largest != i) {
                int tmp = arr[i];
                arr[i] = arr[largest];
                arr[largest] = tmp;
                i = largest;
            } else {
                break;
            }
        }
    }

    int top() {
        return arr[1];
    }

    bool empty() {
        return cnt == 0;
    }

    void remove(int x) {
        int pos = -1;
        for (int i = 1; i <= cnt; i++) {
            if (arr[i] == x) {
                pos = i;
                break;
            }
        }
        if (pos == -1) return;

        arr[pos] = arr[cnt--];

        while (pos > 1) {
            int j = pos >> 1;
            if (arr[j] < arr[pos]) {
                int tmp = arr[pos];
                arr[pos] = arr[j];
                arr[j] = tmp;
                pos = j;
            } else {
                break;
            }
        }

        while (true) {
            int largest = pos;
            int left = pos << 1;
            int right = (pos << 1) | 1;

            if (left <= cnt && arr[left] > arr[largest]) {
                largest = left;
            }
            if (right <= cnt && arr[right] > arr[largest]) {
                largest = right;
            }

            if (largest != pos) {
                int tmp = arr[pos];
                arr[pos] = arr[largest];
                arr[largest] = tmp;
                pos = largest;
            } else {
                break;
            }
        }
    }
};

class Elevator {
private:
    int current_floor;
    bool going_up;
    MinHeap upper_floors;
    MaxHeap lower_floors;

public:
    Elevator() {
        current_floor = 0;
        going_up = true;
    }

    void add(int floor) {
        if (floor > current_floor) {
            upper_floors.push(floor);
        } else {
            lower_floors.push(floor);
        }
    }

    void cancel(int floor) {
        if (floor > current_floor) {
            upper_floors.remove(floor);
        } else {
            lower_floors.remove(floor);
        }
    }

    void action() {
        if (going_up) {
            if (!upper_floors.empty()) {
                current_floor = upper_floors.top();
                upper_floors.pop();
            } else if (!lower_floors.empty()) {
                going_up = false;
                current_floor = lower_floors.top();
                lower_floors.pop();
            }
        } else {
            if (!lower_floors.empty()) {
                current_floor = lower_floors.top();
                lower_floors.pop();
            } else if (!upper_floors.empty()) {
                going_up = true;
                current_floor = upper_floors.top();
                upper_floors.pop();
            }
        }
    }

    int locate() {
        return current_floor;
    }
};

int main() {
    int n;
    scanf("%d", &n);

    Elevator elevator;

    for (int i = 0; i < n; i++) {
        char op[10];
        scanf("%s", op);

        if (op[0] == 'a' && op[1] == 'd') {
            int x;
            scanf("%d", &x);
            elevator.add(x);
        } else if (op[0] == 'c') {
            int x;
            scanf("%d", &x);
            elevator.cancel(x);
        } else if (op[0] == 'a' && op[1] == 'c') {
            elevator.action();
        } else if (op[0] == 'l') {
            printf("%d\n", elevator.locate());
        }
    }

    return 0;
}
