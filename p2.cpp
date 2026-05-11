#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <omp.h>

using namespace std;

void bubbleSeq(vector<int> &a)
{
    int n = a.size();
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j] > a[j + 1])
                swap(a[j], a[j + 1]);
}

void bubblePar(vector<int> &a)
{
    int n = a.size();
    for (int phase = 0; phase < n; phase++)
    {
        int start = phase % 2;
#pragma omp parallel for
        for (int i = start; i < n - 1; i += 2)
        {
            if (a[i] > a[i + 1])
                swap(a[i], a[i + 1]);
        }
    }
}

void mergeVec(vector<int> &a, int l, int m, int r)
{
    vector<int> temp;
    int i = l, j = m + 1;

    while (i <= m && j <= r)
    {
        if (a[i] <= a[j])
            temp.push_back(a[i++]);
        else
            temp.push_back(a[j++]);
    }
    while (i <= m)
        temp.push_back(a[i++]);
    while (j <= r)
        temp.push_back(a[j++]);

    for (int k = 0; k < (int)temp.size(); k++)
        a[l + k] = temp[k];
}

void mergeSeq(vector<int> &a, int l, int r)
{
    if (l >= r)
        return;
    int m = (l + r) / 2;
    mergeSeq(a, l, m);
    mergeSeq(a, m + 1, r);
    mergeVec(a, l, m, r);
}

void mergePar(vector<int> &a, int l, int r)
{
    if (l >= r)
        return;

    if (r - l < 1000)
    { // small part -> sequential
        mergeSeq(a, l, r);
        return;
    }

    int m = (l + r) / 2;

#pragma omp task shared(a) firstprivate(l, m)
    mergePar(a, l, m);

#pragma omp task shared(a) firstprivate(m, r)
    mergePar(a, m + 1, r);

#pragma omp taskwait
    mergeVec(a, l, m, r);
}

bool isSorted(const vector<int> &a)
{
    for (int i = 1; i < (int)a.size(); i++)
        if (a[i - 1] > a[i])
            return false;
    return true;
}

int main()
{
    const int N = 2000;
    vector<int> arr(N);
    srand(time(0));

    for (int i = 0; i < N; i++)
        arr[i] = rand() % 10000;

    vector<int> a1 = arr, a2 = arr, a3 = arr, a4 = arr;

    double t1 = omp_get_wtime();
    bubbleSeq(a1);
    double t2 = omp_get_wtime();

    double t3 = omp_get_wtime();
    bubblePar(a2);
    double t4 = omp_get_wtime();

    double t5 = omp_get_wtime();
    mergeSeq(a3, 0, N - 1);
    double t6 = omp_get_wtime();

    double t7 = omp_get_wtime();
#pragma omp parallel
    {
#pragma omp single
        mergePar(a4, 0, N - 1);
    }
    double t8 = omp_get_wtime();

    cout << "Sequential Bubble Sort Time : " << (t2 - t1) << " sec\n";
    cout << "Parallel Bubble Sort Time   : " << (t4 - t3) << " sec\n";
    cout << "Sequential Merge Sort Time  : " << (t6 - t5) << " sec\n";
    cout << "Parallel Merge Sort Time    : " << (t8 - t7) << " sec\n";

    cout << "Bubble Sort Correct: " << (isSorted(a1) && isSorted(a2) ? "Yes" : "No") << endl;
    cout << "Merge Sort Correct : " << (isSorted(a3) && isSorted(a4) ? "Yes" : "No") << endl;

    return 0;
}
