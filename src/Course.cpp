//Mehmet Selim Yazıcı  26/12/2026
#include "Course.h"
#include "Assessment.h"
#include "Exceptions.h"
#include "Student.h"
#include "GradingPolicy.h"
#include <iomanip>
#include <iostream>


Course::Course(int courseID, const string& name, int credits, int capacity, Instructor* instructor) :
	courseID(courseID),
	name(name),
	credits(credits),
	capacity(capacity),
	status(CourseStatus::Open),
	instructor(instructor),
	policy(nullptr)
{
}
Course::~Course() {

	for (Assessment* x : assessments) {
		delete x;
	}
}
int Course::getID() const { return courseID; }

const string& Course::getName() const { return name; }

int Course::getCredits() const { return credits; }

int Course::getCapacity() const { return capacity; }

CourseStatus Course::getStatus() const { return status; }

Instructor* Course::getInstructor() const { return instructor; }

GradingPolicy* Course::getPolicy() const { return policy; }

const vector<Assessment*>& Course::getAssessments() const { return assessments; }

const vector<Enrollment>& Course::getEnrollments() const { return enrollments; }

void Course::addAssessment(Assessment* a) {

	if (status != CourseStatus::Open) {
		throw InvalidStateException("Ders acik degil!");
	}
	if (a == nullptr) {
		throw NotFoundException("Degerlendirme yok");
	}
	double toplam = 0;
	for (Assessment* x : assessments) { toplam = x->getWeight() + toplam; }

	if (toplam + a->getWeight() > 100) { throw InvalidWeightException("Toplam > 100 olamaz"); }//yeni notla 100 den büyükse

	//throw a girerse fonksiyondan çıkar o yüzden eklemeyi altına yazmak mantıklı
	assessments.push_back(a);//listeye ekle
}

void Course::setPolicy(GradingPolicy* p) {

	if (status != CourseStatus::Open) {
		throw InvalidStateException("Ders acik degil!");
	}
	policy = p;//policy ye p yi atıoz p notlandırma tipi belirlenmiş oluyo
}



Enrollment* Course::findEnrollment(int studentID) {
	for (Enrollment& x : enrollments) {                    //buursa adresi döndürsün
		if (x.getStudent()->getID() == studentID) { return &x; }
	}
	return nullptr;
}


void Course::enroll(Student* s) {

	if (s == nullptr) {
		throw NotFoundException("Ogrenci bulunamadi");
	}

	if (status != CourseStatus::Open) {
		throw InvalidStateException("Ders acik degil!");
	}

	if (findEnrollment(s->getID()) != nullptr) { throw DuplicateEnrollmentException("Zaten kayitli"); }

	if (enrollments.size() >= static_cast<size_t>(capacity)) { throw CapacityExceededException("Max ogrenci kapasitesi asildi"); }


	enrollments.push_back(Enrollment(s));//    explicit Enrollment(Student* student) seklinde tanımlandıgı icin kendisiyle çağrılır
}

void Course::drop(int studentID) {

	if (status != CourseStatus::Open) {
		throw InvalidStateException("Ders acik degil!");
	}

	if (findEnrollment(studentID) == nullptr) { throw NotFoundException("Ogrenci bulunamadi"); }

	for (size_t i = 0;i < enrollments.size();i++) {

		if (enrollments[i].getStudent()->getID() == studentID) {

			enrollments.erase(enrollments.begin() + i);
			return;

		}

	}

}


void Course::startGrading(){

	if (status != CourseStatus::Open) {
		throw InvalidStateException("Ders acik degil!");
	}

if(policy==nullptr){throw NotFoundException("Not politikasi secilmemis");}

double toplam = 0;
for (Assessment* x : assessments) { toplam = x->getWeight() + toplam; }

if (toplam != 100) { throw InvalidWeightException("Toplam agirlik 100 olmali"); }


status = CourseStatus::Grading; // statusu open->grading
}


void Course::enterScore(int studentID, size_t index, double score){

	if (status != CourseStatus::Grading) {
		throw InvalidStateException("Ders not girisi asamasinda degil");}


	if(findEnrollment(studentID)==nullptr){throw NotFoundException("Ogrenci bulunamadi");}

if(index>=assessments.size()){throw InvalidScoreException("Gecersiz sinav numarasi"); }

assessments[index]->validateScore(score);

findEnrollment(studentID)->setScore(index , score);

}

void Course::finalizeGrades() {

	if (status != CourseStatus::Grading) {
		throw InvalidStateException("Ders not girisi asamasinda degil");
	}

	for (Enrollment& x : enrollments) {

	double ort=x.calculateAverage(assessments);

	bool passed = true;               // baştan geçti sayıyoruz

	for (size_t i = 0; i < assessments.size(); i++) {
	
	double puan=0;
	if (i < x.getScores().size()) { puan = x.getScores()[i]; }

	if (!assessments[i]->isPassing(puan)) { passed = false; }




}	
	string harf = policy->letterFor(ort, passed);
	x.setLetterGrade(harf);
	
	
	}
	status = CourseStatus::Finalized; // notlandırma bitti


}

void Course::printGradeList() const {
	cout << courseID << " " << name << endl;

	ios::fmtflags oldFlags = cout.flags();
	streamsize oldPrecision = cout.precision();
	cout << fixed << setprecision(2);

	for (const Enrollment& x : enrollments) { //ID ve isim yazdirir her ogrencinin
		cout << x.getStudent()->getID() << " "
			<< x.getStudent()->getName() << " ";

		const vector<double>& scores = x.getScores();
		for (size_t i = 0; i < assessments.size(); ++i) {
			double puan = (i < scores.size()) ? scores[i] : 0.0;
			cout << puan << " ";
		}

		cout << x.getAverage() << " " << x.getLetterGrade();

		cout << endl;
	}

	cout.flags(oldFlags);
	cout.precision(oldPrecision);
}



void Course::printProperties() const {
	cout << courseID << " " << name << endl;
	cout << "Kredi: " << credits << endl;
	cout << "Kontenjan: " << enrollments.size() << "/" << capacity << endl;
}