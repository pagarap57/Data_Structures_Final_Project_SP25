#include "PriorityQueue.hpp"
#include <limits.h>
using namespace std;

void swap(ItemInfo *a, ItemInfo *b)
{
	// TODO
	ItemInfo temp = *a;
	*a=*b;
	*b=temp;
}

/*
Constructor for our maxHeap implementation
*/
PriorityQ::PriorityQ()
{ 
	// TODO
	capacity = 50;
	heapArr = new ItemInfo[capacity];
	currentSize = 0;
}

PriorityQ::~PriorityQ()
{
	delete [] heapArr;
}

PriorityQ::PriorityQ(int capacity)
{ 
	// TODO
	this->capacity = capacity;
	heapArr = new ItemInfo[this->capacity];
	currentSize = 0;
}
/*
Finds the parent of a node, given its index.
*/
int PriorityQ::parent(int index)
{
	// TODO
	return ((index-1)/2);
}

/*
Returns the left child of a node.
*/
int PriorityQ::leftChild(int index)
{
	// TODO
	return ((2*index)+1);
}

/*
Returns the right child of a node.
*/
int PriorityQ::rightChild(int index)
{
	// TODO
	return ((2*index)+2);
}

ItemInfo* PriorityQ::peek()
{
	// TODO
	if (currentSize <= 0) {
        return nullptr;
    }
    return &heapArr[0];
}

void PriorityQ::heapify(int i)
{
	// TODO
	int max = i;
	if((leftChild(i) < currentSize)&&(heapArr[leftChild(i)].damage > heapArr[max].damage))
	{
		max = leftChild(i);
	}
	if((rightChild(i) < currentSize)&&(heapArr[rightChild(i)].damage > heapArr[max].damage))
	{
		max = rightChild(i);
	}
	if(max != i)
	{
		swap(heapArr[i],heapArr[max]);
		heapify(max);
	}
}

void PriorityQ::insertElement(ItemInfo item)
{
	// TODO
	if (currentSize < capacity) 
	{
        heapArr[currentSize] = item;
        int index = currentSize;
        currentSize++;
        while (index > 0 && heapArr[parent(index)].damage < heapArr[index].damage) {
            swap(&heapArr[parent(index)], &heapArr[index]);
            index = parent(index);
        }
    }
}

/*
Prints the elements in the heap
*/
void PriorityQ::print()
{
	// TODO
	for(int i = 0; i < currentSize; i++)
	{
		cout<<"\t"<<"Item: "<<heapArr[i].itemName<<endl;
		cout<<"\t"<<"Damage: "<<heapArr[i].damage <<endl;
		cout<<"\t"<<"Comment: "<<heapArr[i].comment <<endl;
		cout<<"\t"<<"================="<<endl;
	}
}

// Optional function, use if you need to
void PriorityQ::popHelper(int i) {
	// TODO
}

// Method to remove minimum element (or root) from max heap
void PriorityQ::pop()
{
	// TODO
	if(currentSize <= 0)
	{
		return;
	}
	if (currentSize == 1)
	{
        currentSize--;
        return;
    }

	heapArr[0] = heapArr[currentSize-1];
	currentSize--;
	heapify(0);
}
