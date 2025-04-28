#include<iostream>
#include <vector>
#include<fstream>
#include <cstdlib>
#include <ctime>
#include <chrono>

#include "hash.hpp"
#include "PriorityQueue.hpp"
#include "enemy_graph.hpp"

using namespace std;
using namespace std::chrono;

void displayMenu()//keep it in starter code
{
    cout<<"------------------"<<endl;
    cout<<"1: Build the datastructure (call it only once)"<<endl;
    cout<<"2: Add a new item"<<endl;
    cout<<"3: Peek most powerful item from character"<<endl;
    cout<<"4: Pop most powerful item from character"<<endl;
    cout<<"5: Print all items for character"<<endl;
    cout<<"6: Get number of collisions"<<endl;
    cout<<"7: Print the table"<<endl;
	cout<<"8: Find easiest route through dungeon"<<endl;
    cout<<"9: Exit"<<endl;
    cout<<"------------------"<<endl;

}

int main(int argc, char* argv[])
{
    if (argc <3)
    {
        cout<<"need correct num of arg"<<endl;
    }
    string fname =argv[1];
    int tableSize = stoi(argv[2]);
    
    int ch = 0;
    string chs;
    HashTable ht(5);
    bool built = false;
    while(ch!=9)
    {
        displayMenu();
        cout<<"Give your choice >> ";
        getline(cin, chs);
        ch =stoi(chs);
        switch (ch)
        {
            case 1:{ // bulk build (should only build on first call)
				// TODO
                if(built == false)
                {
                    ht.buildBulk(fname);
                    built = true;
                }else{
                    cout<< "Already built." <<endl;
                }
                break;
            }
            case 2:{ // Insert new items from console
				// TODO
                cout << "Enter character name: ";
                string name;
                getline(cin, name);

                cout << "Enter item name: ";
                string item;
                getline(cin, item);

                cout << "Enter item damage: ";
                string damage;
                getline(cin, damage);

                cout <<"Enter comment: ";
                string comment;
                getline(cin, comment);

                ItemInfo newItem;
                newItem.characterName = name;
                newItem.itemName = item;
                newItem.damage = stoi(damage);
                newItem.comment = comment;

                ht.insertItem(newItem);
                break;
            }
            case 3:{ // Peek 
				//TODO
                cout << "Enter character name: ";
                string name;
                getline(cin, name);

                // Search for the character in the table
                node *character = ht.searchCharacter(name);

                if (character == nullptr)
                {
                    cout << "Character not found." << endl;
                }
                else
                {
                    if (character->pq.isEmpty())
                    {
                        cout << "No items for this character." << endl;
                    }
                    else
                    {
                        ItemInfo *item = character->pq.peek();
                        if (item != nullptr)
                        {
                            cout << "Item" << item->itemName << " || Damage: " << item->damage << " || Comment: " << item->comment <<endl;
                        }
                        else
                        {
                            cout << "Error: Could not retrieve the item from the priority queue." << endl;
                        }
                    }
                }
                break;
            }
            case 4:
            {   // Pop
                // TODO
                cout << " Enter character name: ";
                string name;
                getline(cin, name);
                node *character = ht.searchCharacter(name);
                if (character == nullptr)
                {
                    cout << "Character not found." << endl;
                }
                else
                {
                    if (character->pq.isEmpty())
                    {
                        cout << "No items for this character" << endl;
                    }
                    else
                    {
                        character->pq.pop();
                        cout << "Item has been popped" << endl;
                    }
                }
                break;
            }
            case 5:
            {   // Print all items for character
                // TODO
                cout << "Enter character name: ";
                string name;
                getline(cin, name);

                node *character = ht.searchCharacter(name);

                if (character == nullptr)
                {
                    cout << "Character not found" << endl;
                }
                else
                {
                    if(character->pq.isEmpty())
                    {
                        cout << "Character has no items to print" << endl;
                    }else{
                        character->pq.print();
                    }
                }
                break;
            }
            case 6: { // Display collisions
				// TODO
                cout << "Number of collisions: " <<ht.getNumCollision() << endl;
                break;
			}
            case 7: { // Print table
				// TODO
                ht.printTable();
                break;
			}
			case 8:{ // Find easiest path through dungeon
				cout << "Input dungeon(file name): " << endl;
				string dungeonFile;
				getline(cin, dungeonFile);
				EnemyGraph G;
				G.buildGraphFromFile(dungeonFile);
				cout << G.findEasiestPath(ht) << endl;
				break;
			}
			case 9:
				cout << "Goodbye..." << endl;
				break;
       
            default:
                cout<<"Give a valid entry"<<endl;
                break;
        }
    }
}
