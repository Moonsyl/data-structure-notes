#ifndef DRAWTREE_HH
#define DRAWTREE_HH

#include <ostream>
#include <sstream>
#include <iostream>
#include <cmath>
#include <algorithm>

namespace
{
    // 适配我们的线索二叉树结点！！不要改这里
    #define lChild  lchild
    #define rChild  rchild
    #define data    data
    #define MAXN    (1000)
    #define PERID   (4)

    unsigned int SUM;

    #ifdef _WIN32
    void clear() {
        system("cls");
    }
    #elif __linux__
    void clear() {
        system("clear");
    }
    #endif

    std::string AXIS(int X, int Y) {
        std::stringstream ss;
        ss << "\033[" << Y << ";" << X << "H";
        return ss.str();
    }

    struct DrawNode{
        int x, y, dataSize;
    } axisArray[MAXN];

    template <typename TreePtr>
    int dataSize(TreePtr const& root) {
        std::stringstream ss;
        ss << (root->data);
        return ss.str().length();
    }

    template <typename TreePtr>
    void buildDrawTree(TreePtr const& root, int deep) {
        if (!root) return;

        if (root->lChild)
            buildDrawTree(root->lChild, deep + 1);

        if (SUM == 1) {
            axisArray[SUM] = { 1, deep, dataSize(root) };
        } else {
            axisArray[SUM] = {
                axisArray[SUM - 1].x + axisArray[SUM - 1].dataSize + PERID,
                deep,
                dataSize(root)
            };
        }
        std::cout << AXIS(axisArray[SUM].x, axisArray[SUM].y) << root->data;
        ++SUM;

        if (root->rChild)
            buildDrawTree(root->rChild, deep + 1);
    }

    template <typename TreePtr>
    void Draw(TreePtr const& t) {
        if (!t) {
            std::cout << "空树\n";
            return;
        }
        clear();
        SUM = 1;
        int maxy = 0;

        buildDrawTree(t, 2);

        for (int i = 1; i < SUM; ++i) {
            int x  = axisArray[i].x;
            int y  = axisArray[i].y;
            int p  = 0;
            int px = 0;
            int py = y - 1;

            if (y == 1) continue;

            for (int j = 1; j < SUM; ++j) {
                if (i == j) continue;
                if (axisArray[j].y + 1 == y) {
                    if (!p || std::abs(axisArray[j].x - x) < std::abs(px - x)) {
                        p  = j;
                        px = axisArray[j].x;
                    }
                }
            }
            if (p == 0) continue;

            int s = (2 * x + axisArray[i].dataSize) >> 1;
            std::cout << AXIS(s, py) << '+';

            if (s < px) {
                for (int k = s + 1; k < px; ++k) {
                    std::cout << AXIS(k, py) << '-';
                }
            } else {
                for (int k = px + axisArray[p].dataSize; k < s; ++k) {
                    std::cout << AXIS(k, py) << '-';
                }
            }
            maxy = std::max(maxy, y);
        }

        std::cout << AXIS(1, maxy + 2);
    }
}

#endif

