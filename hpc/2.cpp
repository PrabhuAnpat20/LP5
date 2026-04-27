#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

void merge(vector<int> &nums, int left, int mid, int right)
{
    int j = left;
    int k = mid + 1;
    vector<int> temp;

    while (j <= mid && k <= right)
    {
        if (nums[j] <= nums[k])
        {
            temp.push_back(nums[j]);
            j++; //
        }
        else
        {
            temp.push_back(nums[k]);
            k++;
        }
    }

    while (j <= mid)
    {
        temp.push_back(nums[j]);
        j++;
    }

    while (k <= right)
    {
        temp.push_back(nums[k]);
        k++;
    }

    for (int i = 0; i < temp.size(); i++)
    {
        nums[left + i] = temp[i];
    }
}

void mergeSort(vector<int> &nums, int left, int right)
{
    if (left >= right)
        return;
#pragma omp parallel sections num_threads(2)
    {
#pragma omp section

        mergeSort(nums, left, (left + right) / 2);

#pragma omp section

        mergeSort(nums, (left + right) / 2 + 1, right);
    }
    int mid = (left + right) / 2;

    mergeSort(nums, left, mid);
    mergeSort(nums, mid + 1, right);
    merge(nums, left, mid, right);
}
void bubbleSort(vector<int>& arr) {
    int n = arr.size();

    for(int i = 0; i < n; i++) {

        if(i % 2 == 0) {
            #pragma omp parallel for
            for(int j = 0; j < n - 1; j += 2) {
                if(arr[j] > arr[j + 1]) {
                    swap(arr[j], arr[j + 1]);
                }
            }
        }
        else {
            #pragma omp parallel for
            for(int j = 1; j < n - 1; j += 2) {
                if(arr[j] > arr[j + 1]) {
                    swap(arr[j], arr[j + 1]);
                }
            }
        }
    }
}
int main()
{
    vector<int> arr = {5, 2, 4, 1, 3};
    // Parallel Time
    double start = omp_get_wtime();
    mergeSort(arr, 0, arr.size() - 1);
    double end = omp_get_wtime();
    cout << "Parallel Time: " << end - start << endl;

    for (int x : arr)
    {
        cout << x << " ";
    }

    return 0;
}

//  g++ 2.cpp -fopenmp -o 2
//./2