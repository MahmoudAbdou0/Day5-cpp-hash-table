#include <iostream>
#include <string>
using namespace std;

// Hash Table - Dictionary:

class Node {
  public:
    string key;
    string value;
    Node* next;

    Node(string k, string v){
      this->key = k;
      this->value = v;
      this->next = nullptr;
    }
};

class HashTable{

  Node** table;
  int size;
  public:
    HashTable(int s){
      this->size = s;
      table = new Node*[size];
      for (int i = 0; i< size; i++){
        table[i] = nullptr;
      }
    }

    ~HashTable(){
      for (int i = 0; i< size; i++){
        Node* cur = table[i];
        while(cur != nullptr){
          Node* nextNode = cur->next;
          delete cur;
          cur = nextNode;
        }
        table[i] = nullptr;
      }
      delete[] table;
    }

    int hashFunction(string key){
      int sum = 0;
      for(char c : key){
        sum = sum + c;
      }
      return sum % size;

    }

    void add(string key, string value){
      // calc index of key
      int index = hashFunction(key);
      // check if the key already exist 
      Node* current = table[index];
      while(current != nullptr){
        if(current->key == key){
          current->value = value;
          return;
        }
        current = current->next;
      }
      // if not exist create new node
      Node* newNode = new Node(key, value);
      if(table[index] == nullptr){
        table[index] = newNode;
      }else{
        newNode->next = table[index];
        table[index] = newNode;
      }

    }

    void display(){
      for (int i = 0; i< size; i++){
        Node* cur = table[i];
        while(cur != nullptr){
          cout << "Index " << i << " | Key: " << cur->key << " | Value: "<<  cur->value<< endl;
          
          cur = cur->next;
        }
      }
    }


    string search(string key){
      // find the index of key
      int index = hashFunction(key);
      Node* cur = table[index];
      while(cur != nullptr){
        if(cur->key == key){
          return cur->value;
        }
        cur = cur->next;
      }

      return "Key Not Found";
      
    }
};

int main() {

  HashTable t(10);
  t.add("name", "mahmoud");
  t.add("name", "abdou");
  cout << t.search("name")<< endl;;

  t.add("age", "25");
  t.add("city", "6th of October");
  t.display();


  return 0;

}