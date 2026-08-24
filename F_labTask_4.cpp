#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

bool isOp(char ch){
    return ch=='+'||ch=='-'||ch=='*'||ch =='/';
}

bool isValidExp(const char* exp)
{
    int len=strlen(exp);

    if (len==0)
        return false;

    if (isOp(exp[0])|| isOp(exp[len - 1]))
        return false;

    for (int i=0;i<len-1;i++)
    {
        if (isOp(exp[i]) && isOp(exp[i+1]))
            return false;
    }
    return true;
}

int calculateExp(const char* exp)
{
    int result=0;
    int num =0;
    char op ='+';

    for(int i=0;exp[i]!='\0';i++){

    if (isdigit(exp[i])){

     num=num*10+(exp[i]-'0');
}
else if (isOp(exp[i])){

if(op=='+')
result+=num;

else if(op=='-')
result-=num;

else if(op=='*')
result*= num;

else if(op=='/')
result/=num;


op=exp[i];
num=0;
    }
}

if(op == '+')
result+=num;

else if(op=='-')
result-=num;


else if(op=='*')
result *= num;

else if(op=='/')
result/=num;

return result;
}

int main()
{
char exp[100];

cout<<"Enter expression: "<<endl;
cin>>exp;

if(!isValidExp(exp)){
    cout<<"Invalid Expression"<<endl;
}

else{
cout<<"Result = "<< calculateExp(exp)<<endl;
}
return 0;
}
