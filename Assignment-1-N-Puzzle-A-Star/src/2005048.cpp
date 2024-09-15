#include <bits/stdc++.h>
using namespace std;
int K;
int optCost = 0;
int exploredNodes = 0;
int expandedNodes = 0;
class Node
{
private:
    Node *parent;
    int x, y, heuristicCost, level;
    int **mat;

public:
    Node()
    {
        this->mat = new int *[K];
        for (int i = 0; i < K; i++)
        {
            this->mat[i] = new int[K];
        }
        this->heuristicCost = INT_MAX;
        this->parent = NULL;
        this->level = 0;
        this->x = -1;
        this->y = -1;
    }

    ~Node()
    {
        for (int i = 0; i < K; i++)
        {
            delete[] mat[i];
        }
        delete[] mat;
    }

    Node *createNode(int **mat, int x, int y, int newX,
                     int newY, int level, Node *parent)
    {
        Node *node = new Node;
        node->parent = parent;
        for (int i = 0; i < K; i++)
        {
            for (int j = 0; j < K; j++)
            {
                node->mat[i][j] = mat[i][j];
            }
        }

        swap(node->mat[x][y], node->mat[newX][newY]);
        node->heuristicCost = INT_MAX;

        node->level = level;

        node->x = newX;
        node->y = newY;

        return node;
    }
    Node *getParent()
    {
        return this->parent;
    }
    int **getMat()
    {
        return this->mat;
    }
    int getHeuristicCost()
    {
        return this->heuristicCost;
    }
    int getLevel()
    {
        return this->level;
    }
    int getX()
    {
        return this->x;
    }
    int getY()
    {
        return this->y;
    }
    void setHeuristicCost(int cost)
    {
        this->heuristicCost = cost;
    }
};

int row[] = {1, 0, -1, 0};
int col[] = {0, -1, 0, 1};

int calculateHammingDistance(int **initial, int **final)
{
    // int r = sizeof(initial) / sizeof(initial[0]);
    int count = 0;
    for (int i = 0; i < K; i++)
        for (int j = 0; j < K; j++)
            if (initial[i][j] && initial[i][j] != final[i][j])
                count++;
    return count;
}
int calculateManhattanDistance(int **initial, int **final)
{
    // int r = sizeof(initial) / sizeof(initial[0]);
    int initialRowNum[K * K], initialColNum[K * K], finalColNum[K * K], finalRowNum[K * K];
    for (int i = 1; i < K * K; i++)
    {
        for (int m = 0; m < K; m++)
        {
            for (int n = 0; n < K; n++)
            {
                if (initial[m][n] == i)
                {
                    initialRowNum[i] = m;
                    initialColNum[i] = n;
                }
                if (final[m][n] == i)
                {
                    finalRowNum[i] = m;
                    finalColNum[i] = n;
                }
            }
        }
    }
    int cost = 0;
    for (int i = 1; i < K * K; i++)
    {
        cost += (abs(finalRowNum[i] - initialRowNum[i]) + abs(finalColNum[i] - initialColNum[i]));
    }
    return cost;
}

int isSafe(int x, int y)
{
    return (x >= 0 && x < K && y >= 0 && y < K);
}

void printMatrices(const vector<int **> &matrices, ofstream &outputFile)
{
    for (int q = 0; q < matrices.size(); q++)
    {
        int **mat = matrices[q];
        for (int i = 0; i < K; i++)
        {
            for (int j = 0; j < K; j++)
            {

                if (mat[i][j] == 0)
                {
                    cout << "* ";
                    outputFile << "* ";
                }
                else
                {
                    cout << mat[i][j] << " ";
                    outputFile << mat[i][j] << " ";
                }
            }
            // if (i != K - 1)
            cout << "\n";
            outputFile << "\n";
        }
        cout << "\n";
        outputFile << "\n";
    }
}

void printPath(Node *root, ofstream &outputFile)
{
    if (root == NULL)
        return;

    vector<int **> matrices;
    Node *current = root;

    while (current != NULL)
    {
        matrices.push_back(current->getMat());
        current = current->getParent();
    }

    reverse(matrices.begin(), matrices.end());

    printMatrices(matrices, outputFile);
}

bool compareNodes(Node *lhs, Node *rhs)
{
    return (lhs->getHeuristicCost() + lhs->getLevel()) > (rhs->getHeuristicCost() + rhs->getLevel());
}

string matToString(int **mat)
{
    string x = "";
    for (int i = 0; i < K; i++)
        for (int j = 0; j < K; j++)
        {
            x += to_string(mat[i][j]) + "-";
        }
    return x;
}

void solve(int **initial, int **final, bool isManhattan, ofstream &outputFile)
{
    int x, y;
    int flag = false;
    for (int i = 0; i < K; i++)
    {
        for (int j = 0; j < K; j++)
        {
            if (initial[i][j] == 0)
            {
                x = i;
                y = j;
                flag = true;
                break;
            }
        }
        if (flag)
            break;
    }
    priority_queue<Node *, vector<Node *>, decltype(&compareNodes)> pq(compareNodes);
    unordered_set<string> closedList;

    Node *root = Node().createNode(initial, x, y, x, y, 0, NULL);
    if (!isManhattan)
    {
        root->setHeuristicCost(calculateHammingDistance(initial, final));
    }
    else
    {
        root->setHeuristicCost(calculateManhattanDistance(initial, final));
    }
    pq.push(root);
    closedList.insert(matToString(root->getMat()));
    exploredNodes++;

    while (!pq.empty())
    {
        Node *min = pq.top();
        // optCost+=(min->getLevel() + 1);
        pq.pop();

        if (min->getHeuristicCost() == 0)
        {
            optCost = min->getLevel();
            printPath(min, outputFile);
            return;
        }
        expandedNodes++;

        for (int i = 0; i < 4; i++)
        {
            if (isSafe(min->getX() + row[i], min->getY() + col[i]))
            {

                Node *child = Node().createNode(min->getMat(), min->getX(),
                                                min->getY(), min->getX() + row[i],
                                                min->getY() + col[i],
                                                min->getLevel() + 1, min);

                if (!isManhattan)
                    child->setHeuristicCost(calculateHammingDistance(child->getMat(), final));
                else
                    child->setHeuristicCost(calculateManhattanDistance(child->getMat(), final));
                if (closedList.find(matToString(child->getMat())) == closedList.end())
                {
                    pq.push(child);
                    closedList.insert(matToString(child->getMat()));
                    exploredNodes++;
                }
            }
        }
    }
}
bool isSolve(int **initial)
{
    vector<int> v;
    int x, y;

    for (int i = 0; i < K; i++)
    {
        for (int j = 0; j < K; j++)
        {
            
            if (initial[i][j] == 0)
            {
                x = i;
                y = j;
            }
            else{
                v.push_back(initial[i][j]);
            }
        }
    }
    int rowCount = K - x;
    int inversionCount = 0;
    for (int i = 0; i < v.size(); i++)
    {
        for (int j = i + 1; j < v.size(); j++)
        {
            
                if (v[i] > v[j])
                    inversionCount++;
            
        }
    }
    if (K % 2 != 0)
    {
        if (inversionCount % 2 != 0)
            return false;
        else
            return true;
    }

    else
    {
        if ((rowCount + inversionCount) % 2 != 0)
            return true;
        else
            return false;
    }
}

int main()
{
    int k;
    cout << "Enter grid size & initial board position:\n";
    cin >> k;
    K = k;
    int **initial = new int *[k];
    int **final = new int *[k];
    ofstream outputFile("output.txt");
    if (!outputFile)
    {
        cerr << "Error: Unable to open output file." << endl;
        return 1;
    }
    for (int i = 0; i < k; i++)
    {
        initial[i] = new int[k];
        final[i] = new int[k];
    }

    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < k; j++)
        {
            string input;
            cin >> input;
            if (input == "*")
            {
                initial[i][j] = 0;
            }
            else
            {
                initial[i][j] = stoi(input);
            }
        }
    }

    int num = 1;
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < k; j++)
        {
            if (i == (k - 1) && j == (k - 1))
                final[i][j] = 0;
            else
            {
                final[i][j] = num;
                num++;
            }
        }
    }

    bool isSolvable = isSolve(initial);
    if (!isSolvable)
    {
        cout << "Puzzle is not solvable!" << endl;
        outputFile << "Puzzle is not solvable!" << endl;
        return 0;
    }
    else
    {
        cout << "Puzzle is Solvable\n";
        outputFile << "Puzzle is Solvable\n";
    }
    bool isManhattan = true;
    cout << "\nBoard states for Manhattan heuristic:\n";
    outputFile << "\nBoard states for Manhattan heuristic:\n";
    solve(initial, final, isManhattan, outputFile);
    cout << "\nFor Manhattan heuristic, optimal cost: " << optCost << endl;
    outputFile << "\nFor Manhattan heuristic, optimal cost: " << optCost << endl;

    cout << "\nFor Manhattan heuristic, explored Nodes: " << exploredNodes << endl;
    cout << "\nFor Manhattan heuristic, expanded Nodes: " << expandedNodes << endl;
    outputFile << "\nFor Manhattan heuristic, explored Nodes: " << exploredNodes << endl;
    outputFile << "\nFor Manhattan heuristic, expanded Nodes: " << expandedNodes << endl;

    // cout<<"manhattan distance: "<<calculateManhattanDistance(initial,final)<<endl;

    exploredNodes = 0;
    expandedNodes = 0;
    isManhattan = false;
    optCost = 0;
    cout << "\nBoard states for hamming heuristic:\n";
    outputFile << "\nBoard states for hamming heuristic:\n";
    solve(initial, final, isManhattan, outputFile);
    cout << "\nFor hamming heuristic, optimal cost: " << optCost << endl;
    cout << "\nFor hamming heuristic, explored Nodes: " << exploredNodes << endl;
    cout << "\nFor hamming heuristic, expanded Nodes: " << expandedNodes << endl;
    outputFile << "\nFor hamming heuristic, optimal cost: " << optCost << endl;
    outputFile << "\nFor hamming heuristic, explored Nodes: " << exploredNodes << endl;
    outputFile << "\nFor hamming heuristic, expanded Nodes: " << expandedNodes << endl;
    for (int i = 0; i < K; i++)
    {
        delete[] initial[i];
        delete[] final[i];
    }
    delete[] initial;
    delete[] final;
}