#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    cin >> n;
    vector<int> X(n);
    vector<int> Y(n);
    int Xmax = 0;
    int Ymax = 0;
    for (int i = 0; i < n; i++)
    {
        int x, y;
        cin >> x >> y;
        X[i] = x;
        Y[i] = y;
        if (x > Xmax)
        {
            Xmax = x;
        }
        if (y > Ymax)
        {
            Ymax = y;
        }
    }
    vector<int> visitedX(Xmax, -1);
    vector<int> visitedY(Ymax, -1);

    int sum = 0;
    for (int i = 1; i < n; i++)
    {
        cout<<sum<<endl;
        if (X[i - 1] < X[i])
        {
            while (X[i - 1] != X[i])
            {
                if (visitedX[X[i - 1]] == -1)
                {
                    visitedX[X[i - 1]] = 1;
                    sum++;
                }
                X[i - 1] = X[i - 1] + 1;
            }
        }
        else if (X[i - 1] > X[i])
        {
            while (X[i - 1] != X[i])
            {
                if (visitedX[X[i - 1]] == -1)
                {
                    visitedX[X[i - 1]] = 1;
                    sum++;
                }
                X[i - 1] = X[i - 1] - 1;
            }
        }
        if (Y[i - 1] < Y[i])
        {
            while (Y[i - 1] != Y[i])
            {
                if (visitedY[Y[i - 1]] == -1)
                {
                    visitedY[Y[i - 1]] = 1;
                    sum++;
                }
                Y[i - 1] = Y[i - 1] + 1;
            }
        }
        else if (Y[i - 1] > Y[i])
        {
            while (Y[i - 1] != Y[i])
            {
                if (visitedY[Y[i - 1]] == -1)
                {
                    visitedY[Y[i - 1]] = 1;
                    sum++;
                }
                Y[i - 1] = Y[i - 1] - 1;
            }
        }
    }

    cout << sum << endl;
}