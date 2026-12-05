#include <cstddef>
namespace borisov 
{
	void Dinam()
	{

	}

	void Static()
	{

	}
}
int main()
{
	int num;
	char input, output;
	std::cin >> num >> input >> output;
	if (num == 1)
	{
		borisov::Dinam();
	}
	if (num == 2)
	{
		borisov::Static();
	}

	return 0;
}