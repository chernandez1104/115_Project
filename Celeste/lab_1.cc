#include <iostream>
#include <array>

using namespace std;
const int Size = 10;
//Stack funtion
void Push(int Stack[], int& top, int val) {
	if (top > Size -1) {
		cout << "stack full" << endl;
		return;
	}
	top++;
	Stack[top] = val;
}

int Pop(int Stack[], int& top) {
	if (top == -1) {
		cout << "Stack empty" << endl;
		return -1;
	}
	int popped = Stack[top];
	top--;
	return popped;
}

int Peek(const int Stack[], int top) {
	if (top == -1) {
		cout << "stack empty" << endl;
		return -1;
	}
	return Stack[top];	
}

void Print(const int Stack[], int top) {
	if (top == -1) {
		cout << "stack empty" << endl;
		return;
	}
	cout << "Items in Stack (top to bottom): ";
	for (int i = top; i >= 0; i--) { 
		cout << Stack[i] << ", "; 
	}
	cout << endl;
}
//Linked List functions
struct Node {
	int data;
	Node* next;
};

void Insert_begging(Node*& head, int val) {
	Node* newNode = new Node();
	newNode->data = val;
	newNode->next = head;
	head = newNode; 
}

void Print_list(const Node* head) {
	if (head == nullptr) {
		cout << "List is empty." << endl;
		return;
	}
	cout << "Items in Linked List: ";
	const Node* temp = head;
	while (temp != nullptr) {
		cout << temp->data << ", ";
		temp = temp->next;
	}
	cout << endl;	
}

void Delete_first(Node*& head) {
	if (head == nullptr) {
		cout << "List is empty" << endl;
		return;
	}
	Node* temp = head;
	head = head->next; 
	delete temp;       
}

void Delete_last(Node*& head) {
	if (head == nullptr) {
		cout << "List is empty" << endl;
		return;
	}
	if (head->next == nullptr) {
		delete head;
		head = nullptr;
		return;
	}
	Node* temp = head;
	while (temp->next->next != nullptr) {
		temp = temp->next;
	}
	delete temp->next;
	temp->next = nullptr;
}

int main() {
	//stack function call
	int Stack[Size];
	int top = -1;
	Push(Stack, top, 20);
	Push(Stack, top, 40);
	Push(Stack, top, 60);
	Print(Stack, top);
	int popped = Pop(Stack, top);
	cout << "Item popped: " << popped << endl;
	int peeked = Peek(Stack, top);
	cout << "Item peeked: " << peeked << endl;
	Print(Stack, top);
	cout << endl;
	//linked list funtion calls
	Node* head = nullptr;
	Insert_begging(head, 60);
	Insert_begging(head, 40);
	Insert_begging(head, 20);
	Print_list(head);
	Delete_first(head);
	Print_list(head);
	Delete_last(head);
	Print_list(head);
	while (head != nullptr) {
        	Delete_first(head);
    	}
}
