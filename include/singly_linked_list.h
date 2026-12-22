#pragma once
template<typename T>
class List {
struct Node {
T elem;
Node* next;
Node(): elem(T()), next(nullptr) {
}
};
private:
Node* head=nullptr;
public:
List():head(nullptr) {
}
explicit List(size_t count) : head(nullptr) {
	Node* tail = nullptr;
	for (size_t i = 0; i < count; ++i) {
		Node* node = new Node;
		(*node).elem = T();        
		(*node).next = nullptr;

		if (head == nullptr) {
			head = node;
		}
		else {
			(*tail).next = node;
		}
		tail = node;
	}
}
List(const List& l): head(nullptr) {
	Node* curr = l.head;
	Node* tmp = nullptr;
	while (curr != nullptr) {
		Node* node = new Node;
		(*node).elem = (*curr).elem;
		(*node).next = nullptr;
		if (head == nullptr) {
			head = node;
		}
		else {
			(*tmp).next = node;
		}
		tmp = node;
		curr = (*curr).next;
	}
}
~List() {
	while (head != nullptr) {
		Node* next = (*head).next;
		delete (head);
		head = next;
	}
}
List& operator=(const List& l) {
	if (&l == this) {
		return(*this);
	}
	Node* curr = l.head;
	Node* tmp = head;
	Node* prev = nullptr;//Будет предыдущим относительно tmp куском связного списка. В некоторых ситуациях пригодится.
	while (curr != nullptr && tmp != nullptr) {//Пока в обоих списках есть элементы, просто переписываем
		(*tmp).elem = (*curr).elem;
		prev = tmp;
		tmp = (*tmp).next;
		curr = (*curr).next;
	}
	if (tmp != nullptr) {//в нашем списке есть неиспользованная память
		if (prev == nullptr) {//Понятно, что возможно только в случае пустого l.
			head = nullptr;
		}
		else {
			(*prev).next = nullptr;
		}
		while (tmp != nullptr) {
			Node* next = (*tmp).next;
			delete(tmp);
			tmp = next;
		}
	}
	while (curr != nullptr) {
		Node* node = new Node;
		(*node).elem = (*curr).elem;
		(*node).next = nullptr;
		if (prev == nullptr) {
			head = node;
		}
		else {
			(*prev).next = node;
		}
		prev = node;
		curr = (*curr).next;
	}
	return(*this);
}
List(List&& l): head(l.head) {
	l.head = nullptr;
}
List& operator=(List&& l) {
	if (this != &l) {
		Node* curr = head;
		while (curr != nullptr) {
			Node* next = (*curr).next;
			delete (curr);
			curr = next;
		}
		head = l.head;
		l.head = nullptr;
	}
	return (*this);
}
class Iterator {
private:
	Node* current_;
	explicit Iterator(Node* node) : current_(node) {
	}
	friend class List;   

public:
	Iterator() : current_(nullptr) {}
	T& operator*() const { 
		return (*current_).elem; 
	}
	Iterator& operator++() {
		current_ = (*current_).next;
		return (*this);
	}
	Iterator operator++(int) {        
		Iterator tmp = *this;         
		++(*this);                    
		return (tmp);                   
	}
	bool operator==(const Iterator& other) const {
		return (current_ == other.current_);
	}

	bool operator!=(const Iterator& other) const {
		return (current_ != other.current_);
	}
};
Iterator begin() { 
	return (Iterator(head)); 
}
Iterator end() { 
	return (Iterator(nullptr)); 
}
Iterator insert_front(const T& value) {
	Node* node = new Node;
	(*node).elem = value;
	(*node).next = head;
	head = node;
	return (Iterator(node));
}
Iterator erase_front() {
	if (head == nullptr) {
		return (Iterator(nullptr));
	}
	Node* old = head;
	head = (*head).next;
	delete (old);
	return (Iterator(head));                          
}
Iterator insert_after(Iterator pos, const T& value) {
	if (pos == end()) {
		return (Iterator(nullptr));
	}
	Node* node = new Node;
	(*node).elem = value;
	(*node).next = (*pos.current_).next;
	(*pos.current_).next = node;
	return (Iterator(node));
}
Iterator erase_after(Iterator pos) {
	if (pos == end()) {
		return (Iterator(nullptr));
	}
	Node* target = (*pos.current_).next;
	if (target == nullptr) {
		return (Iterator(nullptr));
	}
	(*pos.current_).next = (*target).next;
	Node* nextAfter = (*target).next;
	delete (target);
	return (Iterator(nextAfter));                    
}
};