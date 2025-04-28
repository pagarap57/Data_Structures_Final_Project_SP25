// CPP program to implement hashing with chaining
#include<iostream>
#include "hash.hpp"
#include<sstream>


using namespace std;


node* HashTable::createNode(string charName, node* nextNode)
{
	// TODO
	node* newNode = new node;
    newNode->characterName = charName;
    newNode->next = nextNode;
    return newNode;
}

HashTable::~HashTable()
{
	for(int i = 0; i < tableSize; i++)
	{
		node* temp = table[i];
		while(temp != nullptr)
		{
			node* next = temp->next;
			delete temp;
			temp = next;
		}
		table[i] = nullptr;
	}
	delete [] table; 
}

HashTable::HashTable(int bsize)
{
	// TODO
	tableSize = bsize;
	numCollision = 0; 
	table = new node*[tableSize];

	for(int i = 0; i < tableSize; i++)
	{
		table[i]= nullptr;
	}
}


void HashTable::printTable()
{
	// TODO
	for(int i = 0; i < tableSize; i++)
    {
        node* temp = table[i];
        if(temp != nullptr)
        {
            cout << "table[" << i << "]: ";
            while(temp != nullptr)
            {
                cout << temp->characterName;
                if (temp->next != nullptr)
                    cout << " -> ";
                temp = temp->next;
            }
            cout << endl;
        }
    }
}


//function to calculate hash function
unsigned int HashTable::hashFunction(string charName)
{
	// TODO
	int index = 0;
	for(size_t i = 0; i < charName.size(); i++)
	{
		index += int(charName[i]);
	}
	return (index% tableSize);
}



node* HashTable::searchCharacter(string charName)
{
	// TODO
	int x = hashFunction(charName);

	node *temp = table[x];
	while (temp != nullptr) //traverse through the entire linked list until nullpointer/matching character name found
	{
		if (temp->characterName == charName)
		{
			return temp; //return the pointer
		}
		temp = temp->next;
	}

	return nullptr; // if the name isn't found
}



//function to insert
void HashTable::insertItem(ItemInfo newItem)
{
	// TODO
	//search using search character, if it returns nullptr, then create new node etc add it to priority queue and stuff
	node* ptrToNode = searchCharacter(newItem.characterName);
	if(ptrToNode != nullptr)
	{
		ptrToNode->pq.insertElement(newItem);
		//add to priority queue
	}else{ // character not found in the table
		node* newNode = createNode(newItem.characterName, nullptr);
		newNode->pq.insertElement(newItem);

		int index = hashFunction(newItem.characterName);

		if(table[index] != nullptr)// collision occurs in this case
		{
			numCollision++;

			node* temp = table[index];

			while(temp->next != nullptr) // go to the end of the chain
			{
				temp = temp->next;
			}
			temp->next = newNode; //add node to end of the chain

		}else{ //empty chain
			table[index] = newNode; 
		}
	}
}


void HashTable:: buildBulk(string fname)
{
    // TODO
	ifstream myFile;
	myFile.open(fname);
	/*if(!myFile.is_open())
	{
		cout<< "error could not open file" << endl;
		return;
	}*/
	string line;
	int index = 0;
	while(getline(myFile,line))
	{
		stringstream ss(line);
		string charName;
		string itmName;
		string dmg;
		string cmnt;
		
		getline(ss,charName,';');
		getline(ss,itmName,';');
		getline(ss,dmg,';');
		getline(ss,cmnt,';');

		ItemInfo item;
		item.characterName = charName;
		item.itemName= itmName;
		item.damage = stoi(dmg);
		item.comment = cmnt;
		insertItem(item);
	}
}

void HashTable::deleteEntry(string charName) {
	// TODO
	node* head = searchCharacter(charName);

	if(head == nullptr)
	{
		cout<< "Character not found" << endl;
		return;
	}
	head->pq.pop();

	if(head->pq.isEmpty())
	{
		int x = hashFunction(head->characterName);
		if(table[x] == head)
		{
			node* temp = table[x];
			table[x] = table[x]->next;
			delete temp;
		}else{
			node* temp = table[x];
			while(temp->next != head)
			{
				temp = temp->next;
			}
			node* temp2 = head->next;
			temp->next = temp2;
			delete head;
		}
	}
}
