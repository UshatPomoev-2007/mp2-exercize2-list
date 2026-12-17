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
List(): head(nullptr) {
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
	while (curr!=nullptr || tmp != nullptr) {
		if (curr != nullptr && tmp != nullptr) {
			(*tmp).elem = (*curr).elem;
			curr = (*curr).next;
			tmp = (*tmp).next;
		}
		if (curr == nullptr) {
			Node* next = (*tmp).next;
			delete(tmp);
			tmp = next;
		}
		if (tmp == nullptr) {
			tmp = new Node;
			(*tmp).elem = (*curr).elem;
			curr = (*curr).next;
		}
	}
	return(*this);
}
};