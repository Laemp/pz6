#include <iostream>
#include <exception>

using namespace std;

class Array {
protected:
    int *data;
    int size;

public:
    Array(int size) {
        this->size = size;
        data = new int[size];
        for (int i = 0; i < size; i++) data[i] = 0;
    }

    Array(const Array &other) {
        size = other.size;
        data = new int[size];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    ~Array() {
        delete[] data;
    }

    void printArray() {
        for (int i = 0; i < size; i++) {
            cout << "data[" << i << "] = " << data[i] << endl;
        }
    }

    void setArray() {
        int value;
        for (int i = 0; i < size; i++) {
            cout << "Enter value for data[" << i << "] [-100 to 100]: ";
            cin >> value;
            if (-100 <= value && value <= 100) {
                data[i] = value;
            } else {
                cerr << "Error: Value out of range." << endl;
                i--;
            }
        }
    }

    void setArray2(int index, int value) {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of range");
        }
        if (value < -100 || value > 100) {
            throw invalid_argument("Value must be between -100 and 100");
        }
        data[index] = value;
    }

    void getArray() {
        int index;
        for (int i = 0; i < size; i++) {
            cout << "Enter index to retrieve [0 to " << size - 1 << "]: ";
            cin >> index;
            if (0 <= index && index < size) {
                cout << "data[" << index << "] = " << data[index] << endl;
            } else {
                cerr << "Error: Invalid index." << endl;
                i--;
            }
        }
    }

    void getArray2(int index) {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of range");
        }

        cout << "data[" << index << "] = " << data[index] << endl;
    }

    void newArray(int newsize) {
        if (newsize <= size) {
            cerr << "Error: New size must be greater than current size." << endl;
            return;
        }
        int *newdata = new int[newsize];
        for (int i = 0; i < size; i++) newdata[i] = data[i];
        for (int i = size; i < newsize; i++) newdata[i] = 0;
        delete[] data;
        data = newdata;
        size = newsize;
        int value;
        cout << "Enter value for new last element data[" << size - 1 << "] [-100 to 100]: ";
        cin >> value;
        setArray2(size - 1, value);
    }

    void sumArray(const Array &b)  {
        int newsize = max(size, b.size);
        int *newdata = new int[newsize];

        for (int i = 0; i < size; i++) newdata[i] = data[i];
        for (int i = size; i < newsize; i++) newdata[i] = 0;
        for (int i = 0; i < b.size; i++) newdata[i] += b.data[i];
        
        delete[] data;
        data = newdata;
        size = newsize;
    }

    void diffArray(const Array &b)  {
        int newsize = max(size, b.size);
        int *newdata = new int[newsize];

        for (int i = 0; i < size; i++) newdata[i] = data[i];
        for (int i = size; i < newsize; i++) newdata[i] = 0;
        for (int i = 0; i < b.size; i++) newdata[i] -= b.data[i];
        
        delete[] data;
        data = newdata;
        size = newsize;
    }
};

int main() {
    Array arr(5);

    try {
        arr.setArray2(0, 10);
        arr.setArray2(1, 20);
        arr.setArray2(2, 300);
    }
    catch (exception& e) {
        cout << "Exception occurred: " << e.what() << endl;
    }

    try {
        arr.getArray2(10);
    }
    catch (exception& e) {
        cout << "Exception occurred: " << e.what() << endl;
    }
}