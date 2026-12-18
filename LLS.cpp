#include<iostream>
#include<string>
using namespace std;

struct etype{
	string name;
	int age;
};


/*-------------------------------------------------------------------------------------------------------------------------------*/
/*--------------------------------------------------------LINKED LIST------------------------------------------------------------*/
/*-------------------------------------------------------------------------------------------------------------------------------*/

struct cell{
	etype element; //the data {name,age} in the cell
	cell* next;    //a pointer to the next cell in the list 
	              // cell [{name,age}, -]-->
};


typedef cell* linkList;
typedef cell* pos;


void NEW(cell*& d){
//Creating a dummy cell d [{,0} , -]--> NULL


	//the code of the procedure
	etype e; 
	e.name = "";
	e.age = 0;   //e = {,0}
	
	d = new cell;  //d [ , -]-->
	d->element = e;
	d->next = NULL; //d [{,0} , -]--> NULL
	                //i.e.  d is a dummy cell
}


/*------------------------------------------------------------------------------------------*/

pos makeNull(linkList& L){
//making the List empty (dummy)
/*
    L [{"",0} , -]-->NULL
*/


	//the code of the function
	NEW(L);
	return L;
}

/*------------------------------------------------------------------------------------------*/

pos end(linkList L){
//returning the pointer to the last cell in the list 
/*
    L [{,0} , -]-->[{name1,age1} , -]-->[{name2,age2} , -]--(returned)-->[{name3,age3} , -]-->NULL
*/
	

	//the code of the function
	pos q;
	q = L;
	while(q->next != NULL){
		q = q->next;
	}
	return q;
}

/*------------------------------------------------------------------------------------------*/


void display(linkList L){
//displaying the Linked List L


	//the code of the procedure
	pos q = L->next;          /*
							      L [{,0} , -]--(q)-->[{name1,age1} , -]-->[{name2,age2} , -]-->NULL
								       q->element.name = name1   and   q->element.age = age1;
							  */
	while(q != end(L)){
		cout<<q->element.name<<"-"<<q->element.age<<", ";
		q = q->next;
	}
	cout<<q->element.name<<"-"<<q->element.age<<endl;
}


/*------------------------------------------------------------------------------------------*/


void insert(etype e, pos p, linkList& L){
//inserting an element (in new cell) IN FRONT OF the cell pointed at by the p
/*
    L [{} , -]-->[{name1,age1} , -]--(p)-->[{name2,age2} , -]--(insertion is here)-->[{name3,age3} , -]-->NULL
*/
	

	//the code of the procedure
	pos temp;       
	temp = p->next; //temp [{name3,age3} , -]-->NULL

	NEW(p->next);  //p->next [{,0} , -]-->NULL
	               /*
				       L [{} , -]-->[{name1,age1} , -]--(p)-->[{name2,age2} , -]-->[{,0} , -]-->NULL
				   */

	p->next->element = e;
	p->next->next = temp; //p->next [{e.name,e.age} , -]-->[{name3,age3} , -]-->NULL
	                      /*
						       L [{} , -]-->[{name1,age1} , -]--(p)-->[{name2,age2} , -]-->[{e.name,e.age} , -]-->[{name3,age3} , -]-->NULL
						  */
}


/*------------------------------------------------------------------------------------------*/


void Delete(pos p, linkList& L){
//deleting an element IN FRONT OF the cell pointed at by the p
/*

    L [{} , -]-->[{name1,age1} , -]--(p)-->[{name2,age2} , -]--(p->next)-->[{name3,age3} , -]--(p->next->next)-->NULL
	then, we want to delete [{name3,age3} , -]-->

*/
	

	//the code of the pocedure
	pos temp;
	temp = p->next;          //temp [{name3,age3} , -]-->NULL
	p->next = p->next->next; /*
							    L [{} , -]-->[{name1,age1} , -]--(p)-->[{name2,age2} , -]--(p->next)-->NULL
							 */
	
	delete temp;     //delete the unused cell  temp [{name3,age3} , -]-->NULL  from the memory
}


/*------------------------------------------------------------------------------------------*/


pos locate(etype e, linkList L){
//returning the pointer to the cell behind the cell containing e
/*
    L [{} , -]-->[{name1,age1} , -]--(returned)-->[{name2,age2} , -]-->[{e.name,e.age} , -]-->NULL
*/
	

	//the code of the function
	pos q;
	q = L;
	while(q->next != NULL){
		if(q->next->element.name == e.name  && q->next->element.age == e.age){
			return q;
		}
		else{
			q = q->next;
		}
	}
	return q;  //NOT found (q here is the pointer to the last cell in the List  endl(L) )
}


/*------------------------------------------------------------------------------------------*/


etype retrieve(pos p, linkList L){
//returning the element in the cell pointed at by the pointer p
//NOTE: p here is a pointer to the cell containing the element NOT to the cell behind it
/*
    L [{} , -]-->[{name1,age1} , -]--(p)-->[{name2,age2} , -]-->[{e.name,e.age} , -]-->NULL
	then, we want to return the element {name2,age2}
*/


	//the code of the function
	return p->element;
}


/*-------------------------------------------------------------------------------------------------------------------------------*/
/*-----------------------------------------------------------STACK---------------------------------------------------------------*/
/*-------------------------------------------------------------------------------------------------------------------------------*/

const int maxLength = 20;

struct Stack {
	etype elements[maxLength];
	int top;
};

void makeNull (Stack& S) {
//empties the stack S

	//the code of the procedure
	S.top = maxLength;
}

/*------------------------------------------------------------------------------------------*/

void display (Stack S) {
//displays the stack S

	//the code of the procedure
	for (int i = maxLength-1 ; i >= S.top ; i--) {
		cout<<S.elements[i].name<<"-"<<S.elements[i].age<<endl;
	}
	cout<<"--------------"<<endl;
}

/*------------------------------------------------------------------------------------------*/

bool empty (Stack S) {
//returns true if the stack S is empty and false otherwise

	//the code of the function
	if (S.top >= maxLength) {
		return true;
	}

	return false;
}

/*------------------------------------------------------------------------------------------*/

etype top (Stack S) {
//returns the first element in the stack S

	//the code of the function
	etype e = {"",0};
	if (!empty(S)) {
		return S.elements[S.top];
	}

	return e;
}

/*------------------------------------------------------------------------------------------*/

void pop (Stack& S) {
//deletes the first element in the stack S

	//the code of the procedure
	if (!empty(S)) {
		S.top += 1; 
	}
	else {
		cout<<"The stack is EMPTY!!!"<<endl;
	}
}

/*------------------------------------------------------------------------------------------*/

void push (etype e, Stack& S) {
//inserts the element e at the top of the stack S

	//the code of the procedure
	if (S.top == 1) {
		cout<<"The stack is FULL!!!"<<endl;
	}
	else {
		S.top -= 1;
		S.elements[S.top] = e;
	}
}



/*-------------------------------------------The Required Procedure-------------------------------------------*/
etype get_from_end_of_the_linked_list (int n, linkList L) {
//this function returns the element in position  n  starting from the end of the linked list L


	//the code of the function
	Stack S;
	makeNull(S);

	pos p = L;
	etype e;

	//fill the stack with the elements of the linked list
	while (p->next != NULL) {
		e = retrieve(p->next,L);
		push(e,S);
		p = p->next;
	}

	//Now pop the first k-1 elements from the stack
	for (int i = 0; i < n-1; i++) {
		pop(S);
	}

	//the required element is now on the top of the stack
	e = top(S);

	return e;
}



/*-------------------------------------------------------------------------------------------------------------------------------*/
/*-------------------------------------------------------------MAIN--------------------------------------------------------------*/
/*-------------------------------------------------------------------------------------------------------------------------------*/


void main(){

	linkList L;
	L = makeNull(L);

	cout<<"Enter the number of elements: ";
	int n;
	cin>>n;
	pos q = L;
	for(int i=0;i<n;i++){
		etype e1;
		cout<<"Name: ";
		cin>>e1.name;
		cout<<" age: ";
		cin>>e1.age;
		insert(e1,q,L);
		q = q->next;
	}
	cout<<"Your elements in a linked list are:"<<endl;
	display(L);

	

	int k;
	cout<<"Enter the position of the element you want to retrieve\nNOTE:the position you enter is considered to be from the end of the list\nThe position is: ";
	cin>>k;

	etype t = get_from_end_of_the_linked_list(k,L);
	cout<<"The required element is:  "<<t.name<<"-"<<t.age<<endl;

	system("pause");
}