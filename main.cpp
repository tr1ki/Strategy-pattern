#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Base interface for sorting strategies
class SortStrategy {
public:
    virtual void sort(vector<int>& arr) = 0;
    virtual string getName() = 0;
    virtual ~SortStrategy() = default;
};

// Bubble sort: compares adjacent elements and swaps them if needed
class BubbleSortStrategy : public SortStrategy {
public:
    void sort(vector<int>& arr) override {
        int n = arr.size();
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - 1 - i; j++) {
                if (arr[j] > arr[j + 1]) {
                    swap(arr[j], arr[j + 1]);
                }
            }
        }
    }
    
    string getName() override {
        return "Bubble Sort";
    }
};

// Insertion sort: builds the final sorted array one item at a time
class InsertionSortStrategy : public SortStrategy {
public:
    void sort(vector<int>& arr) override {
        for (int i = 1; i < arr.size(); i++) {
            int key = arr[i];
            int j = i - 1;
            
            while (j >= 0 && arr[j] > key) {
                arr[j + 1] = arr[j];
                j--;
            }
            
            arr[j + 1] = key;
        }
    }
    
    string getName() override {
        return "Insertion Sort";
    }
};

// Selection sort: repeatedly finds the minimum element and puts it in the right place
class SelectionSortStrategy : public SortStrategy {
public:
    void sort(vector<int>& arr) override {
        for (int i = 0; i < arr.size() - 1; i++) {
            int minIndex = i;
            
            for (int j = i + 1; j < arr.size(); j++) {
                if (arr[j] < arr[minIndex]) {
                    minIndex = j;
                }
            }
            
            swap(arr[i], arr[minIndex]);
        }
    }
    
    string getName() override {
        return "Selection Sort";
    }
};

// Context class that uses a strategy to perform sorting
class SortingContext {
private:
    SortStrategy& strategy;
    
public:
    SortingContext(SortStrategy& strat) : strategy(strat) {}
    
    void executeSort(vector<int>& arr) {
        strategy.sort(arr);
    }
    
    string getStrategyName() {
        return strategy.getName();
    }
};

void printArray(const vector<int>& arr) {
    cout << "[ ";
    for (size_t i = 0; i < arr.size(); i++) {
        cout << arr[i];
        if (i < arr.size() - 1) cout << ", ";
    }
    cout << " ]";
}

int main() {
    cout << "Strategy Pattern Demo: Sorting Algorithms\n";
    cout << "=========================================\n\n";
    
    vector<int> numbers = {64, 34, 25, 12, 22, 11, 90, 5};
    
    cout << "Original array: ";
    printArray(numbers);
    cout << "\n\n";
    
    // Example 1: Using Bubble Sort
    cout << "Example 1: Bubble Sort\n";
    vector<int> arr1 = numbers;
    BubbleSortStrategy bubbleSort;
    SortingContext context1(bubbleSort);
    context1.executeSort(arr1);
    cout << "Strategy used: " << context1.getStrategyName() << "\n";
    cout << "Result: ";
    printArray(arr1);
    cout << "\n\n";
    
    // Example 2: Using Insertion Sort
    cout << "Example 2: Insertion Sort\n";
    vector<int> arr2 = numbers;
    InsertionSortStrategy insertionSort;
    SortingContext context2(insertionSort);
    context2.executeSort(arr2);
    cout << "Strategy used: " << context2.getStrategyName() << "\n";
    cout << "Result: ";
    printArray(arr2);
    cout << "\n\n";
    
    // Example 3: Using Selection Sort
    cout << "Example 3: Selection Sort\n";
    vector<int> arr3 = numbers;
    SelectionSortStrategy selectionSort;
    SortingContext context3(selectionSort);
    context3.executeSort(arr3);
    cout << "Strategy used: " << context3.getStrategyName() << "\n";
    cout << "Result: ";
    printArray(arr3);
    cout << "\n\n";
    
    // Example 4: Switching strategies at runtime
    cout << "Example 4: Runtime strategy switching\n";
    
    vector<int> arr4 = numbers;
    
    cout << "\nFirst, sort with Bubble Sort:\n";
    BubbleSortStrategy bs;
    SortingContext ctx1(bs);
    arr4 = numbers;
    ctx1.executeSort(arr4);
    cout << "Strategy: " << ctx1.getStrategyName() << " -> ";
    printArray(arr4);
    cout << "\n";
    
    cout << "\nThen, sort with Insertion Sort:\n";
    InsertionSortStrategy is;
    SortingContext ctx2(is);
    arr4 = numbers;
    ctx2.executeSort(arr4);
    cout << "Strategy: " << ctx2.getStrategyName() << " -> ";
    printArray(arr4);
    cout << "\n";
    
    cout << "\nFinally, sort with Selection Sort:\n";
    SelectionSortStrategy ss;
    SortingContext ctx3(ss);
    arr4 = numbers;
    ctx3.executeSort(arr4);
    cout << "Strategy: " << ctx3.getStrategyName() << " -> ";
    printArray(arr4);
    cout << "\n";
    
    return 0;
}