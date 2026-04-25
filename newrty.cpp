#include <iostream>
#include <vector>
#include <string>
#include <stack>
using namespace std;

string Supmul(string a, string b){
    int sizea = a.size();
    int sizeb = b.size();
    vector<int> c(sizea + sizeb);
    vector<int> A, B;
    for(int i = 0; i < sizea; i++){
        A.push_back(a[sizea - 1 - i] - '0');
    }
    for(int i = 0; i < sizeb; i++){
        B.push_back(b[sizeb - 1 - i] - '0');
    }

    for(int i = 0; i < sizeb; i++){
        for(int j = 0; j < sizea; j++){
            c[i + j] += B[i] * A[j];
        }
    }

    int t = 0, sizec = c.size();
    for(int i = 0; i < sizec; i++){
        t += c[i];
        c[i] = t % 10;
        t /= 10;
    }

    string temp = "";
    int mk = 0;
    for(int i = 0; i < sizec; i++){
        temp += c[sizec - 1 - i] + '0';
        if(c[sizec - 1 - i] == 0 && mk == 0){
            temp.pop_back();
            continue;
        }
        else{
            mk = 1;
        }
    }

    return (a == "0" || b == "0") ? "0" : temp;
}

string Muladd(string a, string b){
    int sizea = a.size(), sizeb = b.size();
    stack<int> A, B, C;
    for(int i = 0; i < sizea; i++){
        A.push(a[i] - '0');
    }
    for(int j = 0; j < sizeb; j++){
        B.push(b[j] - '0');
    }

    int sizec = C.size();

    int i = 0, t = 0;
    while(i < sizea || i < sizeb){
       int ad1 = 0, ad2 = 0;
        if(!A.empty()){
            ad1 = A.top();
            A.pop();
        }
        if(!B.empty()){
            ad2 = B.top();
            B.pop();
        }
        int inc = (t + ad1 + ad2) % 10;
        t = (t + ad1 + ad2) / 10;
        C.push(inc);
        i++;
    }

    string temp = "";
    while(!C.empty()){
        temp.push_back(C.top() + '0');
        C.pop();
    }

    return temp;

}

int digit(int x){
    if(x == 0){
        return 1;
    }
    else{
        int mydigit = 0;
        while(x > 0){
            mydigit++;
            x /= 10;
        }
        return mydigit;
    }
}

string itos(int x){
    int digitnum = digit(x);
    string temp(digitnum, '\0');
    for(int i = digitnum - 1; i >= 0; i--){
        temp[i] = x % 10 + '0';
        x /= 10;
    }
    return temp;
}

int main(){
    int num; cin >> num;
    string finals = "";
    for(int i = 1; i <= num; i++){
        string temp2 = "1";
        for(int j = i; j >= 1; j--){
            temp2 = Supmul(temp2, itos(j));
        }
        finals = Muladd(finals, temp2);
        cout << finals << endl;
    }

    return 0;
}