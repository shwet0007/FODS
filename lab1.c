/*In a class of N students,
set A contains roll no. of students who like python programming 
set B contains roll no. of studentts who like c++ programming
wap to 1. display the set of students who like either python pr c++
2. display the set of students who like both python and c++
3. display the set of students who like only python
4. display the set of students who like only c++ 
5. display the number of students who like neither python nor c++
while realizing the set, duplicate entries are to be avoided.*/

# include<stdio.h>
# include<stdlib.h>
# define MAX 100

// function to remove duplicates from an array

int remove_duplicate(int arr[],int n){
    int temp[MAX],i,j,k=0;
    for(i=0;i<n;i++){
        int duplicate=0;
        for(j=0; j<k; j++){
            if (arr[i]==temp[j]){
                duplicate=1;
                break;
            }
        }
        if (! duplicate){
            temp[k++]=arr[i];
        }
    }
    for (i=0;i<k;i++){
        arr[i]=temp[i];
    }
    return k;
}

// function to check if an element is present in array 

int is_present(int arr[], int n, int key){
    for(int i=0; i<n; i++){
        if (arr[i]==key)
        return 1;
    }
    return 0;
}

// function to print an array 
void print_array(int arr[], int n){
    if (n==0){
        printf("None\n");
        return;
    }
    for (int i=0;i<n; i++){
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main(){
    int N;
    printf("Enter total number of students(N): ");
    scanf("%d",&N);

    int A[MAX], B[MAX];
    int nA, nB;

    printf("Enter number of students who like python: ");
    scanf("%d", &nA);
    printf("Enter roll numbers of students who like python: ");

    for(int i=0; i<nA; i++){
        scanf("%d",&A[i]);
    }
    nA = remove_duplicate(A,nA);

    printf("Enter number of students who like c++: ");
    scanf("%d", &nB);

    printf("Enter roll numbers of students who like c++: ");
    for(int i=0; i<nB; i++){
        scanf("%d", &B[i]);
    }
    nB=remove_duplicate(B,nB);

    // Union of A and B

    int union_set[MAX],nUnion=0;
    for(int i=0;i<nA;i++){
        union_set[nUnion++]=A[i];
    }
    for(int i=0; i<nB;i++){
        if(!is_present(union_set,nUnion,B[i])){
            union_set[nUnion++]=B[i];
        }
    }

    //Intersection of A and B
    int intersection_set [MAX],nIntersection=0;
    for (int i=0;i<nA;i++){
        if (is_present(B,nB,A[i])){
            intersection_set[nIntersection++]=A[i];
        }
    }
    // Only Python
    int only_python[MAX],nOnlyPython=0;
    for (int i=0;i<nA;i++){
        if (!is_present(B,nB,A[i])){
            only_python[nOnlyPython++]=A[i];
        }
    }
    // Only C++
    int only_cpp[MAX],nOnlyCpp=0;
    for (int i=0;i<nB;i++){
        if (!is_present(A,nA,B[i])){
            only_cpp[nOnlyCpp++]=B[i];
        }
    }
    // Niether python nor c++
    int neither[MAX], nNeither=0;
    for (int i=1; i<=N; i++){
        if (!is_present(A,nA,i) && !is_present(B,nB,i)){
            neither[nNeither++]=i;
        }
    }
    // Display results
    printf("Students who like either python or c++:\n ");
    print_array(union_set, nUnion);
    printf("Students who like both python and c++:\n ");
    print_array(intersection_set, nIntersection);
    printf("Students who like only python:\n ");
    print_array(only_python, nOnlyPython);
    printf("Students who like only c++: \n");
    print_array(only_cpp, nOnlyCpp);
    printf("students who like neither python nor c++: \n");
    print_array(neither, nNeither);
    printf("Total number of students who like neither python nor c++: %d\n", nNeither);
    return 0;
}