#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum languages {
	ENG = 1,
	UKR,
	FRA,
	DEU,
	ESP,
	ITA,
	POL
};

char* language_to_string(int lang) {
	switch (lang) {
	case ENG: return "ENG";
	case UKR: return "UKR";
	case FRA: return "FRA";
	case DEU: return "DEU";
	case ESP: return "ESP";
	case ITA: return "ITA";
	case POL: return "POL";
	default:  return "UNKNOWN"; // на всяк випадок
	}
}

struct node {
	struct node* prev; // Зробимо двозвязний список
	struct node* next; //

	char book_name[64]; // Найдовша назва книги 41, робимо з запасом
	float book_price;
	int book_page_amount;
	int book_language; // Трішки дешевих понтів
	float book_weight;
	int book_release_year;
};

struct node* head = NULL;

void Insert_at_begin(char name[64], float price, int page_amount, int language, float weight, int release_year) {
	
	struct node* new_book = (struct node*)malloc(sizeof(struct node));
	
	if (new_book != NULL) {
		strcpy_s(new_book->book_name, 64, name);
		new_book->book_price = price;
		new_book->book_page_amount = page_amount;
		new_book->book_language = language;
		new_book->book_weight = weight;
		new_book->book_release_year = release_year;

		new_book->next = head; // Звязуємо поточний перший елемент як наступний для нового хеда
		new_book->prev = NULL; // Перший елемент не має попереднього
		if (head != NULL) {    // Перевіряємо, чи існує попередній елемент, щоб не намагатись доступитись до NULL (я завжди це знав і жодного разу не попадався на це)
			head->prev = new_book; 
		}
		head = new_book;
	}
}

void Insert_at_end(char name[64], float price, int page_amount, int language, float weight, int release_year) {

	struct node* new_book = (struct node*)malloc(sizeof(struct node));

	if (new_book != NULL) {
		strcpy_s(new_book->book_name, 64, name);
		new_book->book_price = price;
		new_book->book_page_amount = page_amount;
		new_book->book_language = language;
		new_book->book_weight = weight;
		new_book->book_release_year = release_year;

		new_book->next = NULL; // Останній елемент не має наступного
		
		if (head == NULL) { // Якщо список пустий - новий елемент стає хедом
			new_book->prev = NULL;
			head = new_book;
		} else {
			struct node* temp = head; 
			while (temp->next != NULL) { // Шукаємо останній елемент
				temp = temp->next;
			}
			temp->next = new_book;
			new_book->prev = temp;
		}
	}
}

void Delete_from_begin() {
	if (head != NULL) { // Перевіряємо чи список не пустий
		
		struct node* temp = head; // зберігаємо адресу хеда
		head = head->next;

		if (head != NULL) {
			head->prev = NULL;
		}

		free(temp); // Звільняємо память за адресою старого хеда (для того ми її і зберігали)
	}
}

void Delete_from_end() {
	if (head != NULL) {
		
	struct node* temp = head; // знов зберігаємо адресу хеда

		if (head->next == NULL) { // якщо у списку лише один елемент
			free(head);
			head = NULL;
			return;
		}

		while (temp->next != NULL) { // Шукаємо останній елемент
			temp = temp->next;
		}

		temp->prev->next = NULL;  // обриваємо звязок попереднього з останнім
		free(temp);               // звільняємо память
	}
}



void PrintONE(struct node* b) { // "форматований" вивід аби було красиво і зрозуміло
	if (b == NULL) return;
	printf("\n--------------\n");
	printf("Name : %s\n", b->book_name);
	printf("Price: %.2f\n", b->book_price);
	printf("Pages: %d\n", b->book_page_amount);
	printf("Lang : %s\n", language_to_string(b->book_language));
	printf("Weight: %.2f\n", b->book_weight);
	printf("Year : %d\n", b->book_release_year);
	printf("--------------\n");
}

void PrintALL() {
	if (head != NULL) {

		struct node* cur = head;

		printf("All books in the list:\n");
		while (cur != NULL) {
			PrintONE(cur);
			cur = cur->next;
		}

	}
	else {
		printf("The list is empty !");
	}
}


void Search() { //найлегший пошук, але інші вимагали б складнішої логіки (пошук по назві -> приведення тексту до типового вигляду, його валідація, бла бла бла), а суть завдання інша

	if (head != NULL) {
		printf("Search by year of release\n");
		printf("Please enter the year: "); // після рядка очікуємо від юзера введеня року випуску

		int year = 0;
		scanf_s("%d", &year); // опрацьовуємо ввід, валідація даних - для слабаків

		struct node* cur = head;
		int found = 0;

		int idx = 1;
		while (cur != NULL) { // Проходимось по списку
			if (cur->book_release_year == year) {
				PrintONE(cur);
				found++;
			}
			cur = cur->next;
			idx++;
		}

		if (found == 0) {
			printf("Nothing found !\n");
		}

	}
	else {
		printf("The list is empty !");
	}

}



int main(void) {
	Insert_at_begin("Harry Potter and the Philosopher's Stone", 46.5f, 248, ENG, 1.5f, 1997);
	Insert_at_begin("Harry Potter and the Chamber of Secrets", 28.0f, 352, ITA, 0.75f, 1998);
	Insert_at_begin("Harry Potter and the Prisoner of Azkaban", 30.0f, 317, DEU, 0.8f, 1999);
	Insert_at_begin("Harry Potter and the Goblet of Fire", 35.0f, 636, POL, 1.2f, 2000);
	Insert_at_begin("Harry Potter and the Order of the Phoenix", 40.0f, 766, FRA, 1.4f, 2003);

	//PrintALL();

	Insert_at_end("Harry Potter and the Curse of the MAVLink Protocol", 0.0f, 2000, UKR, 10.0f, 2025);

	//PrintALL();

	//PrintALL();

	//Delete_from_begin();
	//Delete_from_end();

	Search(1999);

	//PrintALL();

	return 0;
}