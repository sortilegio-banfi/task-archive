#include <vector>
#include <algorithm>
using namespace std;

int N;
vector<int> V;


void acquista(int N, vector<int> P) {
    ::N = N;
    ::V = P;
	sort(V.rbegin(), V.rend());
}

bool bs(int testValue, int K, int T)
{
	long long somma = (long long)K * (long long)T;
	vector<int> &v = V;

	for(int i =0; i<v.size(); i++)
	{
		if (v[i] - T > testValue)
			return false;
		if(v[i]-somma > testValue)
			return false;
		if(v[i] <= testValue)
			break;
		somma -= v[i]-testValue;
		if(somma <0)
			return false;
	}
	return true;
}

int ispeziona(int K, int T)
{
	int leftValue = 0;  // fallisce-false
	int rightValue = 1000000001; // true

// corner case se con K e T funziona tutto leftValue=0 è true
	long long somma = (long long)K * (long long)T;
	vector<int> &v = V;

	bool isCornerCase=true;
	for(int i =0; i<v.size(); i++)
	{
		if (v[i] - T > 0)
		{
			isCornerCase = false;
			break;
		}
		if((long long)v[i] > somma)
		{
			isCornerCase = false;
			break;
		}
		somma -= v[i];
		if(somma <0)
		{
			isCornerCase = false;
			break;
		}
	}
	if (isCornerCase == true)
		return 0;

	while(leftValue+1 < rightValue)
	{
		int middle = (leftValue+rightValue)/2;
		bool ris = bs(middle, K, T);
		if (ris == false)
			leftValue = middle;
		else
			rightValue = middle;
	}
	return rightValue;
}
