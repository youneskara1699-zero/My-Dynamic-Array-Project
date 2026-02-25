#include <iostream>
using namespace std;

template <class T>

class clsDynamicArray 
{

protected:
    int _Size = 0;
    T* _TempArray;
  
public:
    T* OriginalArray;

    clsDynamicArray(int Size = 0)
    {
        if (Size < 0)
            Size = 0;

        _Size = Size;

        OriginalArray = new T[_Size];

    }

    ~clsDynamicArray()
    {

        delete[]  OriginalArray;

    }

    bool SetItem(int index, T Value)
    {

        if (index >= _Size || _Size <0)
        {
            return false;
        }

        OriginalArray[index] = Value;
        return true;

    }

    int Size()
    {
        return _Size;
    }

    bool IsEmpty()
    {
        return (_Size == 0 ? true : false);

    }

    void PrintList()

    {

        for (int i = 0; i <= _Size - 1; i++)
        {
            cout << OriginalArray[i] << " ";
        }

        cout << "\n";

    }

    void Resize(int NewSize)
    {
       
        if (NewSize < 0)
        {
            NewSize = 0;
        };

        _TempArray = new T[NewSize];

        if (NewSize < _Size)
            _Size = NewSize;

        for (int i = 0; i < _Size; i++)
        {
            _TempArray[i] = OriginalArray[i];
        }

        _Size = NewSize;

        delete[] OriginalArray;
        OriginalArray = _TempArray;
    
    }
    
    void Reverse()
    {
        _TempArray = new T[_Size];
        int Counter = 0;

        for (int i = _Size-1; i >= 0; i--)
        {
            _TempArray[Counter] = OriginalArray[i];
            Counter++;
        }
        
        delete[] OriginalArray;
        OriginalArray = _TempArray;
    }
    
    void Clear()
    {
        _Size = 0;
        _TempArray = new T[0];
        delete[] OriginalArray;
        OriginalArray = _TempArray;
    }
    
    T GetItem(int Index)
    {
        return OriginalArray[Index];
    }
    
    bool DeleteItemAt(int Index)
    {
        if (Index > _Size || Index <0)
        {
            return false;
        }
        
        _Size--;
        _TempArray = new T[_Size];

        for (int i = 0; i < Index; i++)
        {
            _TempArray[i] = OriginalArray[i];
        }

        for (int i = Index+1; i <= _Size; i++)
        {
            _TempArray[i-1] = OriginalArray[i];
        }
        
        delete[] OriginalArray;
        OriginalArray = _TempArray;
        return true;
    }
    
    void DeleteLastItem()
    {   
        DeleteItemAt(_Size-1);
    }
    
    void DeleteFirstItem()
    {
        DeleteItemAt(0);
    }

    int Find(T value)
    {
        for (int i = 0; i < _Size; i++)
        {
            if (OriginalArray[i] == value)
            {
                return i;
            }    
        }
        
        return -1;
    }
    
    bool DeleteItem(T value)
    {
        int Index = Find(value);

        if (Index == -1)
        {
           return false;
        }
        
        DeleteItemAt(Index);
        return true;
    }
    
    bool InsertAt(int Index, T value)
    {
        if (Index > _Size || Index <0)
        {
            return false;
        }
        
        _Size++;
        _TempArray = new T[_Size];

        for (int i = 0; i < Index; i++)
        {    
            _TempArray[i] = OriginalArray[i];
        }

        _TempArray[Index] = value;
  
        for (int i = Index; i < _Size-1; i++)
        {
            _TempArray[i+1] = OriginalArray[i]; 
        }
        
        delete[] OriginalArray;
        OriginalArray = _TempArray;
        return true;      
    }
    
    bool InsertAtBeginning(T value)
    {
        return InsertAt(0,value);
    }
    
    bool InsertBefore(int Index, T value)
    {
        if (Index < 1)
            return InsertAt(0, value);
        else
           return InsertAt(Index-1, value);  
    }
    
    bool InsertAfter(int Index, T value)
    {
        if (Index >= _Size)
            return InsertAt(_Size-1, value);
        else
           return InsertAt(Index+1, value);
    }

    bool InsertAtEnd(T value)
    {
        return InsertAt(_Size,value);
    }
    
};

int main()
{
   clsDynamicArray <int> MyDynamicArray(5);
   
   MyDynamicArray.SetItem(0, 10);
   MyDynamicArray.SetItem(1, 20);
   MyDynamicArray.SetItem(2, 30);
   MyDynamicArray.SetItem(3, 40);
   MyDynamicArray.SetItem(4, 50);
   
   cout << "\nIs Empty: " << MyDynamicArray.IsEmpty();
   cout << "\nArray Size: " << MyDynamicArray.Size();
   cout << "\nArray Items: \n";
   MyDynamicArray.PrintList();
     
   cout << "\nItem(2): " << MyDynamicArray.GetItem(2);

   MyDynamicArray.Reverse();

   cout << "\nArray Items after reverse:\n";
   MyDynamicArray.PrintList();
  
   MyDynamicArray.DeleteItemAt(2);

   cout << "\nArray Items after deleting Item(2): \n";
   cout << "\nArray Size: " << MyDynamicArray.Size() << "\n";
   MyDynamicArray.PrintList();

   MyDynamicArray.DeleteLastItem();

   cout << "\nArray Items after deleting Last Item: \n";
   cout << "\nArray Size: " << MyDynamicArray.Size() << "\n";
   MyDynamicArray.PrintList();

   MyDynamicArray.DeleteFirstItem();

   cout << "\nArray Items after deleting First Item: \n";
   cout << "\nArray Size: " << MyDynamicArray.Size() << "\n";
   MyDynamicArray.PrintList();

    int Index = MyDynamicArray.Find(30);

    if (Index == -1)
      cout << "\nItem was NOT found :-(: \n";
    else
      cout << "\n30 is found at Index: "<< Index <<"\n";
    
    MyDynamicArray.DeleteItem(30);

    cout << "\nArray Items after deleting 30: \n";
    cout << "\nArray Size: " << MyDynamicArray.Size() << "\n";
    MyDynamicArray.PrintList();

    MyDynamicArray.InsertAt(2, 500);
    
    cout << "\nArray Items after inserting 500 index 2: \n";
    cout << "\nArray Size: " << MyDynamicArray.Size() << "\n";
    MyDynamicArray.PrintList();

    MyDynamicArray.InsertAtBeginning(400);
    
    cout << "\nArray Items after inserting 400 at Beginning: \n";
    cout << "\nArray Size: " << MyDynamicArray.Size() << "\n";
    MyDynamicArray.PrintList();

    MyDynamicArray.InsertBefore(2,500);
    
    cout << "\nArray Items after inserting 500 before index 2: \n";
    cout << "\nArray Size: " << MyDynamicArray.Size() << "\n";
    MyDynamicArray.PrintList();

    MyDynamicArray.InsertAfter(2,600);
    
    cout << "\nArray Items after inserting 600 after index 2: \n";
    cout << "\nArray Size: " << MyDynamicArray.Size() << "\n";
    MyDynamicArray.PrintList();
   
    MyDynamicArray.InsertAtEnd(800);
    
    cout << "\nArray Items after inserting 800 at End: \n";
    cout << "\nArray Size: " << MyDynamicArray.Size() << "\n";
    MyDynamicArray.PrintList();

    MyDynamicArray.Resize(2);

   cout << "\n\nArray Size: " << MyDynamicArray.Size();
   cout << "\nArray Items after resize to 2: \n";
   MyDynamicArray.PrintList();
   
   MyDynamicArray.Resize(10);

   cout << "\n\nArray Size: " << MyDynamicArray.Size();
   cout << "\nArray Items after resize to 10: \n";
   MyDynamicArray.PrintList();


    MyDynamicArray.Clear();

    cout << "\nArray Items after Clear()\n";
    MyDynamicArray.PrintList();


    return 0;
}

