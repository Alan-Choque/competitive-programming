#include<iostream>
#include<string>
using namespace std;
int main(){
	int N;
	cin>>N;
	int leds_por_digito[] = {6,2,5,5,4,5,6,3,7,6};
	while(N--){
		int total_leds;
		string V;
		cin>>V;
		for (char digito :V) {
            total_leds += leds_por_digito[digito - '0'];
        }
        cout<<total_leds<<" leds"<<endl;
        total_leds = 0;
		
	}
}
