#pragma once
#include<iostream>
using namespace std;
template <class T>
struct list_node
{
	list_node* next;
	list_node* prev;
	T data;
	list_node(const T& n=T())
		:data(n),next(nullptr),prev(nullptr)
	{ }
};
template<class T>
struct list_iterator
{
	typedef list_node<T> node;
	node* _node;
	list_iterator(node* n=nullptr)
		:_node(n)
	{}
	T& operator*()
	{
		return _node->data;
	}
	list_iterator& operator++()
	{
		_node = _node->next;
		return *this;
	}
	list_iterator& operator--()
	{
		_node = _node->prev;
		return _node;
	}
	bool operator!=(const list_iterator& it)
	{
		return _node != it._node;
	}
};
template<class T>
class List
{
	typedef list_node<T> node;
public:
	typedef list_iterator<T> iterator;
	List()
	{
		_head = new node(T());
		_head->next = _head;
		_head->prev = _head;
	}
	iterator begin()
	{
		return iterator(_head->next);
	}
	iterator end()
	{
		return iterator(_head);
	}
	void push_back(const T& value)
	{
		node* newnode = new node(value);
		node* tail = _head->prev;
		tail->next = newnode;
		newnode->next = _head;
		newnode->prev = tail;
		_head->prev = newnode;
	}
	void pop_back()
	{
		node* tail = _head->prev;
		node* prev = tail->prev;
		prev->next = _head;
		_head->prev = prev;
		delete tail;
	}
	void find(const T& value)
	{
		node* cur = _head->next;
		while (cur != _head)
		{
			if (cur->data == value)
			{
				cout << "Found: " << value << endl;
				return;
			}
			cur = cur->next;
		}
		cout << "Not Found: " << value << endl;
	}
private:
	node* _head;
};
int main()
{
	List<int> lst;
	lst.push_back(1);
	lst.push_back(2);
	lst.push_back(3);
	for (auto it = lst.begin(); it != lst.end(); ++it)
	{
		cout << *it << " ";
	}
	cout << endl;
	lst.find(2);
	lst.find(4);
	lst.pop_back();
	for (auto it = lst.begin(); it != lst.end(); ++it)
	{
		cout << *it << " ";
	}
	cout << endl;
	return 0;
}