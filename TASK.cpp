#include<iostream>
using namespace std;

class libraryItem 
{
 protected:
	 string id;
	 string title;
	 string writer;
	 bool isAvailable;
 public:
	libraryItem (string i, string t, string w)
	{
		id = i;
		title = t;
		writer = w;
		isAvailable = true;
	}
	libraryItem(string i, string t)
	{
		id = i;
		title = t;	
		writer = "Unknown";
		isAvailable = true;
	}
	virtual void displayItem() = 0;
	virtual void checkOut() = 0;
	virtual void returnItem() = 0;
	 
	virtual ~libraryItem() 
	{
		cout << "libraryItem distructer called for " << title << endl;
	}
};
class book : public libraryItem
{
protected:
	int page;
	string category;
public:
	book(string id, string t, string a, int p, string g) : libraryItem(id, t, a)
	{
		page = p;
		category = g;
	}
	book(string id, string t, string a) : libraryItem(id, t, a)
	{
		page = 0;
		category = "General";

	}
	void checkOut() override
	{
		if (isAvailable)
		{
			isAvailable = false;
			cout << "Book " << title << " checked out successfully!\n";
		}
		else
		{
			cout << "Sorry! " << title << "is already checked out.\n";
		}
	}
	void returnItem() override
	{
		isAvailable = true;
		cout << "Book " << title << " returned successfully!\n";
	}
	void displayItem()  override
	{
		cout << "Book : \n";
		cout << "ID      : " << id << "\n" << endl;
		cout << "Title   : " << title << "\n" << endl;
		cout << "Author  : " << writer << "\n" << endl;
		cout << "Pages   : " << page << "\n" << endl;
		cout << "Genre   : " << category << "\n" << endl;
		cout << "Status  : " << (isAvailable ? "Available" : "Checked Out") << "\n" << endl;
	}
	virtual ~book()
	{
		cout << "book destructor called for : " << title << endl;
	}
};
class referenceBook :public book 
{
protected:
	string edition;

public:
	referenceBook(string id, string t, string a,int p, string g, string ed): book(id, t, a, p, g) 
	{
		edition = ed;
	}
	void checkOut() override 
	{
		cout<< title<<"\nIs a Reference Book. It's for Library use only!\n"<<endl;
	}
	void returnItem() override {
		cout << "Reference books are not issued. Nothing to return.\n";
	}

	void displayItem () override 
	{
		cout << "Reference Book :\n";
		cout << "ID      : " << id << "\n";
		cout << "Title   : " << title << "\n";
		cout << "Author  : " << writer << "\n";
		cout << "Pages   : " << page << "\n";
		cout << "Category : " << category << "\n";
		cout << "Edition : " << edition << "\n";
		cout << "Status  : Library Use Only\n";
	}

	virtual ~referenceBook() 
	{
		cout << "Referance Book Distructor called for: " << title << endl;
	}

};
class DigitalBook : public referenceBook
{
private:
	string URL;
	int    totalDownloads;
	int    downloadCount;

public:
	DigitalBook(string id, string t, string a,int p, string g, string ed, string url): referenceBook(id, t, a, p, g, ed)
	{
		URL = url;
		totalDownloads = 5;
		downloadCount = 0;
	}

	void checkOut() override
	{
		if (downloadCount < totalDownloads) 
		{
			downloadCount++;
			cout <<  title << " downloaded successfully!\n"<<endl;
			cout << "URL  for download is    : " << URL << "\n"<<endl;
			cout << "Downloads : " << downloadCount<< "/" << totalDownloads << "\n";
		}
		else
		{
			cout << "Download limit is already reached for "<< title << "\n"<<endl;
		}
	}

	void returnItem() override
	{
		cout << "Digital books aren't not needed to be returned.\n";
	}

	void displayItem () override 
	{
		cout << " Digital Book : \n";
		cout << "ID        : " << id << "\n"<<endl;
		cout << "Title     : " << title << "\n"<<endl;
		cout << "Author    : " << writer << "\n"<<endl;
		cout << "Edition   : " << edition << "\n"<<endl;
		cout << "URL       : " << URL << "\n"<<endl;
		cout << "Downloads : " << downloadCount<< "/" << totalDownloads << "\n"<<endl;
	}

	virtual ~DigitalBook()
	{
		cout << "DigitalBook's destructor called for: " << title << endl;
	}
};
int main() 
{
	cout << "\t        LIBRARY MANAGEMENT SYSTEM     \t\n"<<endl;

	libraryItem* lib[4];

	// Constructor overloading shown (compile-time polymorphism)
	lib[0] = new book("B001", "C++ Programming",
		"Bjarne Stroustrup", 900, "Technology");

	lib[1] = new book("B002", "Islamiat Guide", "Ahmed Ali");
	lib[2] = new referenceBook("R001", "Oxford Dictionary","Oxford Press", 1500, "Language", "5th");
	lib[3] = new DigitalBook("D001", "Data Structures","Mark Allen", 700, "CS", "3rd","www.library.com/ds");

	cout << "\t ALL LIBRARY ITEMS\t\n"<<endl;
	for (int i = 0; i < 4; i++) 
	{
		lib[i]->displayItem();
	}

	cout << "\n\t CHECKOUT OPERATIONS \t\n";
	lib[0]->checkOut();   
	lib[0]->checkOut();   
	lib[1]->checkOut();   
	lib[2]->checkOut();   
	lib[3]->checkOut();  
	lib[3]->checkOut();   

	cout << "\n\t RETURN OPERATIONS\t\n"<<endl;
	lib[0]->returnItem();  
	lib[2]->returnItem();  
	lib[3]->returnItem(); 

	cout << "\n\t UPDATED STATUS \t\n"<<endl;
	for (int i = 0; i < 4; i++)
	{
		lib[i]->displayItem();
	}

	cout << "\n\t FREEING MEMORY \t\n"<<endl;
	for (int i = 0; i < 4; i++)
	{
		delete lib[i];
	}

	cout << "\n\t Program ended successfully \t\n";
	return 0;
}
