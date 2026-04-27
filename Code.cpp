#include<iostream>
using namespace std;

char* Encrypt(int key[2][2],char* text)
{
    static char temp[1000];
    int product[2][1];
    int P[2][1];
    int i=0,t = 0;

    if(strlen(text) % 2 != 0)
    {
        text[strlen(text)] = 'Z';
        text[strlen(text) + 1] = '\0';
    }

    while(text[i]!='\0')
    {
        P[0][0]=text[i++]-'A';
        P[1][0]=text[i++]-'A';

        for(int j=0;j<2;j++)
        {
            product[j][0] = 0;
            for(int k=0;k<2;k++)
            {
                product[j][0] += (key[j][k] * P[k][0]);
            }
            product[j][0] = (product[j][0] % 26 + 26) % 26;

            temp[t++] = char (product[j][0] + 'A');
        }
    }

    temp[t]='\0';
    return temp;
}

char* Decrypt(int key[2][2], char* text)
{
    static char temp[1000];
    int adj[2][2];
    int inverse[2][2];
    int C[2][1];
    int product[2][1];

    int det = 0, x = 0;
    int i = 0, t = 0;

    adj[0][0] = key[1][1];
    adj[0][1] = -key[0][1];
    adj[1][0] = -key[1][0];
    adj[1][1] = key[0][0];

    det = key[0][0]*key[1][1] - key[0][1]*key[1][0];
    det = (det % 26 + 26) % 26;

    for(int j = 0; j < 26; j++)
    {
        if((det * j) % 26 == 1)
        {
            x = j;
            break;
        }
    }

    if(x == 0)
    {
        cout << "Invalid key!\n";
        temp[0] = '\0';
        return temp;
    }

    for(int j = 0; j < 2; j++)
    {
        for(int k = 0; k < 2; k++)
        {
            inverse[j][k] = (x * adj[j][k]) % 26;
            if(inverse[j][k] < 0)
            {    
                inverse[j][k] += 26;
            }
        }
    }

    while(text[i] != '\0' && text[i+1] != '\0')
    {
        C[0][0] = text[i++] - 'A';
        C[1][0] = text[i++] - 'A';

        for(int j = 0; j < 2; j++)
        {
            product[j][0] = 0;

            for(int k = 0; k < 2; k++)
            {
                product[j][0] += inverse[j][k] * C[k][0];
            }

            product[j][0] = (product[j][0] % 26 + 26) % 26;
            temp[t++] = product[j][0] + 'A';
        }
    }

    temp[t] = '\0';

    if(t > 0 && temp[t-1] == 'Z')
    {
        temp[t-1] = '\0';
    }

    return temp;
}
char* ConvertUpperCase(char* text)
{
    static char temp[1000];
    char extras;
    int t=0;

    for(int i=0;text[i]!='\0';i++)
    {
        if(text[i]>='a' && text[i]<='z')
        {
            temp[t++] = char(int(text[i]) - 32);
        }
        else if(text[i]>='A' && text[i]<='Z')
        {
            temp[t++]=text[i];
        }
    }

    temp[t]='\0';

    return temp;
}

int main()
{
    int option;
    int key[2][2];
    char* text=new char[1000];

    cout<<"1. Encryption.\n";
    cout<<"2. Decryption.\n";
    cout<<"Option: ";
    cin>>option;

    cout<<"Enter Text: ";
    cin.ignore();
    cin.getline(text,1000);

    cout<<"Enter Key: \n";
    for(int i=0;i<2;i++)
    {
        for(int j=0;j<2;j++)
        {
            cout<<"Key["<<i<<"]["<<j<<"]:";
            cin>>key[i][j];
        }
    }

    char* Upper = ConvertUpperCase(text);
    
    if(option==1)
    {
        char* answer = Encrypt(key,Upper);


        cout<<"Encrypted Text: ";
        for(int i=0;answer[i]!='\0';i++)
        {
            cout<<answer[i];
        }
    }
    else if(option==2)
    {
        char* answer = Decrypt(key,Upper);

        cout<<"Decrypted Text: ";
        for(int i=0;answer[i]!='\0';i++)
        {
            cout<<answer[i];
        }
    }
    else
    {
        cout<<"Invalid Option....\n";
    }

    delete[] text;

    return 0;
}