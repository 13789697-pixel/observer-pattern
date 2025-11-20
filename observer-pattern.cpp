#include <iostream>
using namespace std;

class IObserver {
public:
	virtual void update(const string& newText) = 0;
	virtual ~IObserver() = default;
};
//зберігає текст і два спостерігачі//
class Subject {
private:
	string text;
	IObserver* observer1 = nullptr;
	IObserver* observer2 = nullptr;
public:
	void attach(IObserver* obs, int slot) {
		if (slot == 1)
			observer1 = obs;
		else if (slot == 2)
			observer2 = obs;
	}
	void settext(const string& t) {
		text = t;
		notify();
	}
	void notify() {
		if (observer1)
			observer1->update(text);
		if (observer2)
			observer2->update(text);
	}
};
class TextBox : public IObserver {
private:
	string disText;
	string name;
public: 
	TextBox (const string&n) : name(n){}
	void update(const string& newtext) override {
		disText = newtext;
		cout << name << " updated." << disText << endl;
	}
};
int main() {
	Subject model;
	TextBox textbox1("TextBox1");
	TextBox textbox2("TextBox2");

	model.attach(&textbox1, 1);
	model.attach(&textbox2, 2);

	model.settext("hello");
	model.settext("observer pattern in action");
	return(0);
}