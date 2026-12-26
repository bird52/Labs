#include<iostream>
#include "Point_2D.h"
#include "Point_3D.h"
int main() {

	Point_3D z(Point_3D(1, 2));
	std::cout << z;
	Point_2D* arr[5]{};
	arr[0] = &z;
	arr[1] = new Point_2D(1, 3);
	arr[2] = new Point_3D(5, 1, 6);
	arr[3] = new Point_2D(1, 1);
	arr[4] = new Point_3D;
	///ïîñ÷èòàòü ñóììó òî÷åê 8,7,6
	size_t counter2D{};
	size_t counter3D{};
	size_t counter{};
	Point_2D sum2d;
	Point_3D sum3d;
	Point_3D sum;
	for (size_t i = 0; i < 5; ++i) {
		arr[i]->print(std::cout);//ïîëèìîğôèçì
		Point_3D* temp = dynamic_cast<Point_3D*>(arr[i]);
		if (temp) {
			++counter3D;
			sum3d += *temp;//ğàçûìåíîâàë çíà÷èò ïîëó÷èë îáüåêò
		}
		else {
			++counter2D;
			sum2d += *arr[i];
		}
	}
	
	std::cout << '\n';
	std::cout << "num of point2d " << counter2D << '\n' << sum2d << '\n' << "num of point3d " << counter2D << '\n' << sum3d;
	for (int i = 1; i < 5; ++i) {
		delete arr[i];
	}
}
//ÊËÀÑÑ ÍÀÇÛÂÀÅÒÑß ÏÎËÈÌÎĞÔÍÛÌ - ÅÑËÈ ÎÍ ÑÎÄÅĞÆÈÒ ÕÎÒß ÁÛ ÎÄÍÓ ÂÈĞÒÓÀËÜÍÓŞ ÔÓÍÊÖÈŞ!!!!
//ÔÓÍÊÖÈß ßÂËßÅÒÑß ÂÈĞÒÓÀËÜÍÎÉ (ÏÅĞÅÎÏĞÅÄÅËÅÍÍÎÉ),ÅÑËÈ ÅÅ ÑÈÃÍÀÒÓĞÀ ÎÄÈÍÀÊÎÂÀß È Â ÁÀÇÎÂÎ È Â ÏĞÎÈÇÂÎÄÍÎÌ ÊËÀÑÑÅ
//ÑÂÎÉÑÒÂÀ ÂÈĞÒÓÀËÜÍÎÑÒÈ ÏĞÎßÂËßŞÒÑß ÏĞÈ ÂÛÇÎÂÅ ×ÅĞÅÇ ÓÊÀÇÀÒÅËÜ ÍÀ ÁÀÇÎÂÛÉ ÊËÀÑÑ
//ÂÌÅÑÒÎ ÓÊÀÇÀÒÅËß(ÑÑÛËÊÈ) ÍÀ ÁÀÇÎÂÛÉ ÊËÀÑÑ ÌÎÆÍÎ ÏÅĞÅÄÀÂÀÒÜ ÓÊÀÇÀÒÅËÜ(ÑÑÛËÊÓ) ÍÀ ÁÀÇÎÂÛÉ ÊËÀÑÑ ÈËÈ ÍÀ ÏĞÎÈÇÂÎÄÍÛÉ
//ÂÌÅÑÒÎ Point2D* ÌÎÆÅÌ ÏÅĞÅÄÀÂÀÒÜ Point3D* È Point2D*.ÍÀÎÁÎĞÎÒ ÍÅËÜÇß
//dynamic_cast - äèíàìè÷åñêîå ïğåîáğàçîâàíèå òèïîâ âî âğåìÿ âûïîëíåíèÿ ïğîãğàììû....
//ïğîâåğÿåò, ìîæåò ëè îí ïğåîáğàçîâàòü îáúåêò ê æåëàåìîìó òèïó, ğàáîòàåò òîëüêî ñ óêàçàòåëÿìè è ññûëêàìè,åñëè îí íå ìîæåò 
// ïğåîáğàçîâàòü íàø îáúåêò ê íóæíîìó òèïó îí âåğíåò nullptr (åñëè ñ óêàçàòåëÿìè ğàáîòàåò),ëèáî èñêëş÷íèå std::bad_cast
//dynamic_cast ğàáîòàåò òîëüêî ñ ïîëèìîğôíûìè êëàññàìè
//typeid