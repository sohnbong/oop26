#include <iostream>
#include <memory>

class Entity {
public:
	Entity() { std::cout << "Constructor!\n"; }
	~Entity() { std::cout << "Destructor!\n"; }
	void print(const std::string& s) { std::cout << s << "\n"; }
};

int main()
{
	// with raw pointer
	Entity* ptr = new Entity();
	ptr->print("raw ptr");
	delete ptr;

	// with smart pointer
	std::unique_ptr<Entity> entity1 = std::make_unique<Entity>();
	//auto entity1 = std::make_unique<Entity>();

	entity1->print("entity1");

	//std::unique_ptr<Entity> entity2 = entity1;  // compile error! 
                                                    // requiring unique owner
	std::unique_ptr<Entity> entity2 = std::move(entity1);  // ownership transfer

	std::shared_ptr<Entity> entity3 = std::make_shared<Entity>();
	//auto entity3 = std::make_shared<Entity>();

	std::shared_ptr<Entity> entity4 = entity3; 
	//auto entity4 = entity3;

	entity3->print("entity3");
	entity4->print("entity4");

	std::unique_ptr<Entity[]> entityArr = std::make_unique<Entity[]>(3); 
	//auto entityArr = std::make_unique<Entity[]>(3);
	entityArr[0].print("entityArr[0]");
	entityArr[1].print("entityArr[1]");
	entityArr[2].print("entityArr[2]");
	return 0;
}
