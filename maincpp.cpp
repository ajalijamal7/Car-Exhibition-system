#include <iostream>
#include <algorithm> 
#include <string>
#include <iomanip>
#include <windows.h>
#include <conio.h> 


using namespace std;


class Car {
public:
	string Vin, Make, Model, Transmission, EngineType, Color;

	int Quantity = 0;

	double SellingPrice, PurchasePrice, RentPrice;

	bool Rented = false;

	Car* next;
};

class Showroom {

private:
	Car* head;

	void DeleteCar(Car* T) {
		if (head == T) {
			head = head->next;
			delete T;
		}
		else {
			Car* pre = head;
			while ((pre != NULL) && (pre->next != T)) {
				pre = pre->next;
			}
			pre->next = T->next;
			T->next = NULL;
			delete T;
		}
	}


public:

	Showroom() {
		head = NULL;
	}

	Car* Search(string Vin) {
		Car* cur = head;
		while (cur != NULL) {
			if (cur->Vin == Vin)
				return cur;
			cur = cur->next;
		}
		return NULL;
	}





	void DisplayCar(Car* cur) {
		if (IsEmpty()) {
			cout << endl;
			cout << string(40, '-') << endl;
			cout << "|  The showroom is empty!  |" << endl;
			cout << string(40, '-') << endl;
		}
		else {
			cout << endl << string(40, '-') << endl << endl;
			cout << left << setw(15) << "Vin" << " : " << cur->Vin << endl;
			cout << left << setw(15) << "Make" << " : " << cur->Make << endl;
			cout << left << setw(15) << "Model" << " : " << cur->Model << endl;
			cout << left << setw(15) << "Color" << " : " << cur->Color << endl;
			cout << left << setw(15) << "Transmission" << " : " << cur->Transmission << endl;
			cout << left << setw(15) << "Engine Type" << " : " << cur->EngineType << endl;
			cout << left << setw(15) << "Purchase Price" << " : $" << fixed << setprecision(2) << cur->PurchasePrice << endl;
			cout << left << setw(15) << "Selling Price" << " : $" << fixed << setprecision(2) << cur->SellingPrice << endl;
			cout << left << setw(15) << "Rent Price" << " : $" << fixed << setprecision(2) << cur->RentPrice << endl;

			cout << left << setw(15) << "Status" << " : " << (cur->Rented ? "Rented" : "Available") << endl;

		}
	}


	



	void SearchSpeceficCar(int searchchoice, string value) {

		Car* cur;
		string valueLower = value;
		transform(valueLower.begin(), valueLower.end(), valueLower.begin(), ::tolower);

		switch (searchchoice) {

		case 1:
			cur = Search(value);
			if (cur != NULL) {
				DisplayCar(cur);
			}
			else    cout << "Car with VIN " << value << " not found." << endl;

			break;



		case 2:
			cur = head;

			while (cur != NULL) {
				string makeLower = cur->Make;
				transform(makeLower.begin(), makeLower.end(), makeLower.begin(), ::tolower);

				if (makeLower == valueLower) {
					DisplayCar(cur);
				}
				cur = cur->next;

			}

			break;




		case 3:
			cur = head;
			while (cur != NULL) {

				string modelLower = cur->Model;
				transform(modelLower.begin(), modelLower.end(), modelLower.begin(), ::tolower);


				if (modelLower == valueLower) {

					DisplayCar(cur);


				}
				cur = cur->next;
			}
			break;

		case 4:
			cur = head;
			while (cur != NULL) {
				string transLower = cur->Transmission;
				transform(transLower.begin(), transLower.end(), transLower.begin(), ::tolower);


				if (transLower == valueLower) {

					DisplayCar(cur);
				}
				cur = cur->next;
			}
			break;

		default:cout << "Invalid choice! Please enter a valid option" << endl;
		}


	}

	void EditCar(string Vin, int EditChoice);


	bool IsEmpty() {
		if (head == NULL)
			return true;
		return false;
	}




	void ViewCars() {
		if (head == NULL) {
			cout << endl;
			cout << string(40, '-') << endl;
			cout << "|  The showroom is empty!  |" << endl;
			cout << string(40, '-') << endl;
		}
		else {
			Car* cur = head;
			while (cur != NULL) {

				DisplayCar(cur);

				cur = cur->next;
			}
		}
	}


	void AddCar(string Vin, string Make, string Model, string Transmission, string EngineType, string Color, double SellingPrice, double PurchasePrice, double RentPrice) {


		Car* NewCar = new Car;
		NewCar->Vin = Vin;
		NewCar->Make = Make;
		NewCar->Model = Model;
		NewCar->Transmission = Transmission;
		NewCar->EngineType = EngineType;
		NewCar->Color = Color;
		NewCar->PurchasePrice = PurchasePrice;
		NewCar->SellingPrice = SellingPrice;
		NewCar->RentPrice = RentPrice;
		NewCar->Quantity = 1;

		NewCar->next = head;
		head = NewCar;


	}




	bool SellCar(string Vin) {
		Car* E = Search(Vin);

		if (E != NULL) {
			E->Quantity--;
			if (E->Quantity == 0) {
				DeleteCar(E);
			}
			return true;
		}
		return false;

	}

	double SellProfit(string Vin) {
		double totalProfit = 0;
		Car* cur = Search(Vin);
		
		if (cur != NULL) {
			totalProfit += cur->SellingPrice - cur->PurchasePrice;
		}
		return totalProfit;
	}

	double RentProfit(int RentedDays,string Vin) {
		double RentProfit = 0;
		Car* cur = Search(Vin);
		if (cur != NULL) {
			RentProfit += (cur->RentPrice * RentedDays*1.0);
		}
		return RentProfit;
	}



	bool RentCar(string Vin) {
		Car* E = Search(Vin);
		if (E != NULL && !E->Rented) {
			E->Rented = true;
			return true;
		}
		return false;
	}

	bool ReturnedCar(string Vin) {
		Car* E = Search(Vin);
		if (E != NULL && E->Rented) {
			E->Rented = false;
			return true;
		}
		return false;
	}


};

void CapatalizeAll(string& S) {
	if (!S.empty()) {
		transform(S.begin(), S.end(), S.begin(), ::toupper);
	}

}
void CapatalizeFirst(string& S) {
	if (!S.empty()) {
		S[0] = toupper(S[0]);
	}

}


void Showroom::EditCar(string Vin, int EditChoice) {

	Car* E = Search(Vin);
	string vin, make, model, Transmission, EngineType, Color;
	double SellingPrice, PurchasePrice, RentPrice;

	if (E == NULL && EditChoice!=9) {
		cout << "Car not found!" << endl;
		return;
	}






		switch (EditChoice) {
	

		case 1:
			cout << "Enter new Make: ";
			cin >> make;
			CapatalizeAll(make);
			E->Make = make;
			break;

		case 2:

			cout << "Enter new Model: ";
			cin >> model;
			CapatalizeFirst(model);
			E->Model = model;
			break;

		case 3:

			cout << "Enter new Transmission: ";
			cin >> Transmission;
			CapatalizeFirst(Transmission);
			E->Transmission = Transmission;
			break;

		case 4:

			cout << "Enter new Engine Type: ";
			cin >> EngineType;
			CapatalizeFirst(EngineType);
			E->EngineType = EngineType;
			break;

		case 5:

			cout << "Enter new Color: ";
			cin >> Color;
			CapatalizeFirst(Color);
			E->Color = Color;
			break;

		case 6:

			cout << "Enter new selling price: ";
			cin >> SellingPrice;
			E->SellingPrice = SellingPrice;
			break;

		case 7:
			cout << "Enter new purchase Price: ";
			cin >> PurchasePrice;
			E->PurchasePrice = PurchasePrice;
			break;

		case 8:

			cout << "Enter new Rent Price: ";
			cin >> RentPrice;
			E->RentPrice = RentPrice;
			break;


	
		case 9:
			cout << endl << "Exiting Editing..." << endl;
			break;


		default: 
			cout << "Invalid choice! Please enter a valid option" << endl;
			break;


		}

	

}









int main() {

	string Vin, Make, Model, Transmission, EngineType, Color;
	double SellingPrice, PurchasePrice, RentPrice;
	double sellProfit = 0, rentprofit = 0;
	int choice;

	Showroom S;

	do {
		cout << left << setw(15) << string(25, '-') << endl;
		cout << left << setw(15) << "   SHOWROOM MAIN MENU       " << endl;
		cout << left << setw(15) << string(25, '-') << endl << endl;
		cout << left << setw(15) << "1. Add a Car" << endl;
		cout << left << setw(15) << "2. Sell a Car" << endl;
		cout << left << setw(15) << "3. View Available Cars" << endl;
		cout << left << setw(15) << "4. Rent a Car" << endl;
		cout << left << setw(15) << "5. Unrent a Car" << endl;
		cout << left << setw(15) << "6. Search a Specific Car" << endl;
		cout << left << setw(15) << "7. Profit" << endl;
		cout << left << setw(15) << "8. Edit a car" << endl;
		cout << left << setw(15) << "9. Exit" << endl << endl;
		cout << left << setw(15) << string(25, '-') << endl << endl;
		cout << left << setw(15) << "Enter your choice: ";
		cin >> choice;

		while (cin.fail()) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Invalid input! Please enter a number: ";
			cin >> choice;
		}


		cout << endl << endl;

		switch (choice) {
		case 1:
			cout << left << setw(15) << "Enter Car Details:" << endl;
			cout << string(40, '-') << endl;
			cout << "Vin: ";
			cin >> Vin;
			if (S.Search(Vin) == NULL) {
				cout << "Make: ";
				cin >> Make;
				CapatalizeAll(Make);
				cout << "Model: ";
				cin >> Model;
				CapatalizeFirst(Model);
				cout << "Transmition: ";
				cin >> Transmission;
				CapatalizeFirst(Transmission);
				cout << "Engine Type: ";
				cin >> EngineType;
				CapatalizeFirst(EngineType);
				cout << "Color: ";
				 cin>>Color;
				CapatalizeFirst(Color);
				cout << "Purchase Price: $";
				cin >> PurchasePrice;
				cout << "Selling Price: $";
				cin >> SellingPrice;
				cout << "RentPrice (Per Day): $";
				cin >> RentPrice;


				cout << endl << endl;
				S.AddCar(Vin, Make, Model, Transmission, EngineType, Color, SellingPrice, PurchasePrice,RentPrice);

				cout << "Car added successfully!" << endl;
			}
			else cout << endl << "A Car with VIN " << Vin << " already exists." << endl;

			Sleep(2000);
			system("cls");
			break;

		case 2:
			cout << "Enter VIN of the car to sell: ";
			cin >> Vin;
			sellProfit += S.SellProfit(Vin);
			if (S.SellCar(Vin)) {
				cout << "Car sold successfully!" << endl;
			}
			else {
				cout << "Car not found!" << endl;
			}

			Sleep(2000);
			system("cls");

			break;

		case 3:
			if (!S.IsEmpty())
				cout << "Viewing Available Cars:" << endl << endl;
			S.ViewCars();
			cout << endl << endl;

			cout << "Press any key to return to the main menu...";
			_getch();
			system("cls");
			break;

		case 4:
			int RentDays;
			cout << "Vin: ";
			cin >> Vin;
			cout << "RentDays: ";
			cin >> RentDays;
			rentprofit += S.RentProfit(RentDays, Vin);
			if (S.RentCar(Vin))
				cout << endl << "The car has been successfully rented!" << endl << endl;
			else cout << endl << "Car not found or it is already rented out.Please try again" << endl << endl;
			Sleep(2000);
			system("cls");
			break;


		case 5:
			cout << "Vin: ";
			cin >> Vin;
			if (S.ReturnedCar(Vin))
				cout << "The car has been successfully returned!" << endl;
			else
				cout << "Car not found or wasn't rented." << endl;

			Sleep(2000);
			system("cls");
			break;


		case 6:
			int SearchChoice;
			do {

				cout << "Search by:\n";
				cout << "1. VIN\n";
				cout << "2. Make\n";
				cout << "3. Model\n";
				cout << "4. Transmission\n";
				cout << "5. Exit\n";
				cout << "Enter your choice: ";
				cin >> SearchChoice;

				while (cin.fail()) {
					cin.clear();
					cin.ignore(1000, '\n');
					cout << "Invalid input! Please enter a number: ";
					cin >> SearchChoice;
				}

				switch (SearchChoice) {

				case 1:
					cout << "Enter Vin: ";
					cin >> Vin;
					S.SearchSpeceficCar(1, Vin);
					break;

				case 2:
					cout << "Enter Make: ";
					cin >> Make;
					CapatalizeAll(Make);
					S.SearchSpeceficCar(2, Make);
					break;

				case 3:
					cout << "Enter Model: ";
					cin >> Model;
					CapatalizeFirst(Model);
					S.SearchSpeceficCar(3, Model);
					break;

				case 4:
					cout << "Enter Transmission: ";
					cin >> Transmission;
					CapatalizeFirst(Transmission);
					S.SearchSpeceficCar(4, Transmission);
					break;

				case 5:
					cout << endl << "Exiting Search..." << endl;
					break;

				default:
					cout << "Invalid choice! Please enter a valid option" << endl;
					break;
				}
				cout << "Press any key to return to the main menu...";
				_getch();
				system("cls");

			} while (SearchChoice != 5);
			break;

		case 7:
			cout << "Sell Profit  = $" << fixed << setprecision(2) << sellProfit << endl;
			cout << "Rent Profit  = $" << fixed << setprecision(2) << rentprofit << endl;
			cout << "Total Profit = $" << fixed << setprecision(2) << (sellProfit + rentprofit) << endl;

			cout << "Press any key to return to the main menu...";
			_getch();
			system("cls");
			break;


		case 8: 
			int EditChoice;
			cout << "Enter Vin to edit a car: ";
			cin >> Vin;
			cout << "\nEditing Car : " << endl << endl;
			string(40, '=');
			
	
			do {
				S.DisplayCar(S.Search(Vin));
				cout << endl << endl;
				cout << "1. Edit Make" << endl;
				cout << "2. Edit Model" << endl;
				cout << "3. Edit Transmission " << endl;
				cout << "4. Edit EngineType" << endl;
				cout << "5. Edit Color" << endl;
				cout << "6. Edit Selling Price" << endl;
				cout << "7. Edit Purchase Price " << endl;
				cout << "8. Edit Rent Price " << endl;
				cout << "9. Exit Editing" << endl << endl;
				cout << "Enter your choice: ";
				cin >> EditChoice;

				S.EditCar(Vin, EditChoice);

				Sleep(2000);
				system("cls");
			} while (EditChoice!=9);
			break;
			Sleep(2000);
			system("cls");

		case 9:
			cout << endl << "Exiting program..." << endl;
			break;

		default:
			cout << "Invalid choice! Please enter a valid option" << endl;
			Sleep(1000);
			system("cls");
		}

	} while (choice != 9);

	return 0;
}