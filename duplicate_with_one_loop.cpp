#include<iostream>
using namespace std;

#define INF 99999;

void main() {

	int A[] = {1, 3, 6, 2, 2, 3, 4, 4, 4, 5, 5, 6}, B[20], n = 12;
	
	for(int i = 0; i < n; i++) {
		B[i] = A[i];
	}

	int i = 0, j = 0, c = 0;
	for( ; i != n; ) {
		if(B[i] == B[j] && i < j) {
			c++;
			B[j] = j - INF;
		}

		if(c == 1) {
			cout<<B[i]<<" is repeated!"<<endl;
			c = 0;
			i++;
			j = 0;
		}
		else {
			j++;
			if(j == n) {
				c = 0;
				i++;
				j = 0;
			}
				
		}
	}
	
	system("pause");
}