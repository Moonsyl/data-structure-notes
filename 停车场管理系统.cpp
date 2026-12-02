#include <iostream>
using namespace std;
struct Car {
    int id;
    int inTime;
};
#define MAXSIZE 100
struct SeqStack {
    Car data[MAXSIZE];
    int top;
    SeqStack() { top = -1; }
    bool isEmpty() { return top == -1; }
    bool isFull() { return top == MAXSIZE - 1; }
    bool push(Car c) {
        if (isFull()) return false;
        data[++top] = c;
        return true;
    }
    bool pop(Car &c) {
        if (isEmpty()) return false;
        c = data[top--];
        return true;
    }
    bool getTop(Car &c) {
        if (isEmpty()) return false;
        c = data[top];
        return true;
    }
};
struct QNode {
    Car data;
    QNode *next;
    QNode(Car c) : data(c), next(NULL) {}
};
struct LinkQueue {
    QNode *front, *rear;
    LinkQueue() {
        front = rear = new QNode({0,0}); 
    }
    bool isEmpty() { return front == rear; }
    void enqueue(Car c) {
        QNode *p = new QNode(c);
        rear->next = p;
        rear = p;
    }
    bool dequeue(Car &c) {
        if (isEmpty()) return false;
        QNode *p = front->next;
        c = p->data;
        front->next = p->next;
        if (rear == p) rear = front;
        delete p;
        return true;
    }
};
int main()
{
    int n;
    cout << "请输入停车场最大容量n：";
    cin >> n;
    SeqStack park;    
    SeqStack temp;    
    LinkQueue road;   

    char op;
    int id, t;
    while (cin >> op >> id >> t)
    {
        if (op == 'E') break; 

        if (op == 'A') 
        {
            Car newCar = {id, t};
            if (park.top < n - 1)
            {
                park.push(newCar);
                cout << "【到达】车牌" << id << "，进入停车场，位置：" << park.top + 1 << endl;
            }
            else
            {
                road.enqueue(newCar);
                cout << "【到达】车牌" << id << "，停车场已满，进入便道等待" << endl;
            }
        }
        else if (op == 'D') 
        {
            Car outCar;
            bool found = false;
            while (!park.isEmpty())
            {
                park.getTop(outCar);
                if (outCar.id == id)
                {
                    park.pop(outCar);
                    found = true;
                    break;
                }
                else
                {
                    Car tmpCar;
                    park.pop(tmpCar);
                    temp.push(tmpCar);
                }
            }
            if (!found)
            {
                cout << "【警告】车牌" << id << "不在停车场内！" << endl;
                while (!temp.isEmpty())
                {
                    Car tmpCar;
                    temp.pop(tmpCar);
                    park.push(tmpCar);
                }
                continue;
            }
            int stayTime = t - outCar.inTime;
            int fee = stayTime;
            cout << "【离开】车牌" << id << "，停留时长：" << stayTime << "小时，费用：" << fee << "元" << endl;
            while (!temp.isEmpty())
            {
                Car tmpCar;
                temp.pop(tmpCar);
                park.push(tmpCar);
            }
            if (!road.isEmpty())
            {
                Car fromRoad;
                road.dequeue(fromRoad);
                fromRoad.inTime = t; 
                park.push(fromRoad);
                cout << "【便道驶入】车牌" << fromRoad.id << " 从便道进入停车场，位置：" << park.top + 1 << endl;
            }
        }
    }
    cout << "\n===== 模拟结束 =====" << endl;
    return 0;
}

