#include <iostream>
#include <vector>

using namespace std;

int main()
{
	string s1("abc");
	string s2("def");
	vector<string> v;
	v.reserve(2);
	v.push_back(s1);
	v.push_back(move(s2));

	cout << "s1:" << s1 << std::endl;
	cout << "s2:" << s2 << std::endl;

	cout << "v[0]:" << v[0] << std::endl;
	cout << "v[1]:" << v[1] << std::endl;
	return 0;
}
