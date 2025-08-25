#include <iostream>
#include <vector>
#include <regex>
#include <mutex>
#include <thread>     // za std::thread i std::this_thread
#include <chrono>     // za std::chrono::seconds, sleep_for
using namespace std;

const char* PORUKA = "\n-------------------------------------------------------------------------------\n"
"0. PROVJERITE DA LI PREUZETI ZADACI PRIPADAJU VASOJ GRUPI (G1/G2)\n"
"1. SVE KLASE TREBAJU POSJEDOVATI ADEKVATAN DESTRUKTOR\n"
"2. NAMJERNO IZOSTAVLJANJE KOMPLETNIH I/ILI POJEDINIH DIJELOVA DESTRUKTORA CE BITI OZNACENO KAO TM\n"
"3. SPASAVAJTE PROJEKAT KAKO BI SE SPRIJECILO GUBLJENJE URADJENOG ZADATKA\n"
"4. ATRIBUTI, NAZIVI METODA..., TE BROJ I TIP PARAMETARA MORAJU BITI IDENTICNI...\n"
"5. IZUZETAK BACITE SAMO U METODAMA U KOJIMA JE TO NAZNACENO.\n"
"6. SVE METODE POZVANE U MAIN?U ZADATKA TREBAJU POSTOJATI...!\n"
"7. NA KRAJU ISPITA SVOJE RJESENJE KOPIRAJTE U .DOCX FAJL...\n"
"8. RJESENJA ZADATKA POSTAVITE NA FTP SERVER...\n"
"9. NEMOJTE POSTAVLJATI VISUAL STUDIO PROJEKTE, VEÆ SAMO .DOCX FAJL...\n"
"10. SVE NEDOZVOLJENE RADNJE TOKOM ISPITA CE BITI SANKCIONISANE!\n"
"11. ZA POTREBE TESTIRANJA, U MAIN?U...!\n"
"12. ZA IZRADU ISPITNOG RJESENJA KORISTITI VISUAL STUDIO 2022...\n"
"13. NA KRAJU ISPITA PROVJERITE...\n"
"-------------------------------------------------------------------------------\n";

const char* crt = "\n-------------------------------------------\n";

enum Drzava { ENGLESKA, SPANIJA, HOLANDIJA, FRANCUSKA, BOSNA_I_HERCEGOVINA };


string GenerisiID(int broj) {
	string brojStr = to_string(broj);
	int brojNula = 4 - brojStr.length();
	if (brojNula < 0) brojNula = 0;

	string rezultat = "ID#";
	for (int i = 0; i < brojNula; i++) rezultat += "0";

	if (brojNula > 0)
		rezultat += "-" + brojStr;
	else
		rezultat += brojStr;

	return rezultat;
}

bool ValidirajID(const char* ID) {
	return regex_match(ID, regex(R"(^ID#0{1,3}-[1-9][0-9]{0,2}$)"));
}

char* GetNizKaraktera(const char* sadrzaj, bool dealociraj = false) {
	if (!sadrzaj) return nullptr;
	int vel = strlen(sadrzaj) + 1;
	char* temp = new char[vel];
	strcpy_s(temp, vel, sadrzaj);
	if (dealociraj) delete[] sadrzaj;
	return temp;
}

template<class T1, class T2, int max>
class Kolekcija {
	T1* _elementi1[max];
	T2* _elementi2[max];
	int* _trenutno;
public:
	Kolekcija() {
		_trenutno = new int(0);
		for (int i = 0; i < max; i++) {
			_elementi1[i] = nullptr;
			_elementi2[i] = nullptr;
		}
	}
	Kolekcija(const Kolekcija& obj) {
		_trenutno = new int(*obj._trenutno);
		for (int i = 0; i < *_trenutno; i++) {
			_elementi1[i] = new T1(*obj._elementi1[i]);
			_elementi2[i] = new T2(*obj._elementi2[i]);
		}
	}
	Kolekcija& operator=(const Kolekcija& obj) {
		if (this != &obj) {
			for (int i = 0; i < *_trenutno; i++) {
				delete _elementi1[i];
				delete _elementi2[i];
			}
			delete _trenutno;
			_trenutno = new int(*obj._trenutno);
			for (int i = 0; i < *_trenutno; i++) {
				_elementi1[i] = new T1(*obj._elementi1[i]);
				_elementi2[i] = new T2(*obj._elementi2[i]);
			}
		}
		return *this;
	}
	~Kolekcija() {
		for (int i = 0; i < *_trenutno; i++) {
			delete _elementi1[i];
			delete _elementi2[i];
		}
		delete _trenutno;
	}
	bool AddElement(const T1& el1, const T2& el2) {
		if (*_trenutno >= max) return false;
		for (int i = 0; i < *_trenutno; i++)
			if (*_elementi1[i] == el1 && *(_elementi2[i]) == el2)
				return false;
		_elementi1[*_trenutno] = new T1(el1);
		_elementi2[*_trenutno] = new T2(el2);
		(*_trenutno)++;
		return true;
	}
	Kolekcija& InsertAt(int lokacija, const T1& el1, const T2& el2) {
		if (lokacija < 0 || lokacija > *_trenutno || *_trenutno >= max)
			throw exception("Invalid InsertAt parameters");
		for (int i = *_trenutno; i > lokacija; i--) {
			_elementi1[i] = _elementi1[i - 1];
			_elementi2[i] = _elementi2[i - 1];
		}
		_elementi1[lokacija] = new T1(el1);
		_elementi2[lokacija] = new T2(el2);
		(*_trenutno)++;
		return *this;
	}
	Kolekcija<T1, T2, max>* RemoveRange(int from, int to) {
		if (from < 0 || to >= *_trenutno || from > to)
			throw exception("Invalid range for RemoveRange");
		Kolekcija<T1, T2, max>* nova = new Kolekcija<T1, T2, max>();
		for (int i = from; i <= to; i++) {
			nova->AddElement(*_elementi1[i], *_elementi2[i]);
		}
		int count = to - from + 1;
		for (int i = to + 1; i < *_trenutno; i++) {
			_elementi1[i - count] = _elementi1[i];
			_elementi2[i - count] = _elementi2[i];
		}
		(*_trenutno) -= count;
		for (int i = *_trenutno; i < *_trenutno + count; i++) {
			_elementi1[i] = nullptr;
			_elementi2[i] = nullptr;
		}
		return nova;
	}
	T1& getElement1(int lokacija) const { return *_elementi1[lokacija]; }
	T2& getElement2(int lokacija) const { return *_elementi2[lokacija]; }
	int getTrenutno() const { return *_trenutno; }
	friend ostream& operator<<(ostream& COUT, Kolekcija& obj) {
		for (int i = 0; i < *obj._trenutno; i++)
			COUT << obj.getElement1(i) << " " << obj.getElement2(i) << endl;
		return COUT;
	}
};

class Vrijeme {
	int* _sat;
	int* _minuta;
	int* _sekunda;
public:
	Vrijeme(int sat = 10, int minuta = 0, int sekunda = 0) {
		_sat = new int(sat);
		_minuta = new int(minuta);
		_sekunda = new int(sekunda);
	}
	Vrijeme(const Vrijeme& obj) {
		_sat = new int(*obj._sat);
		_minuta = new int(*obj._minuta);
		_sekunda = new int(*obj._sekunda);
	}
	Vrijeme& operator=(const Vrijeme& obj) {
		if (this != &obj) {
			*_sat = *obj._sat;
			*_minuta = *obj._minuta;
			*_sekunda = *obj._sekunda;
		}
		return *this;
	}
	~Vrijeme() {
		delete _sat; delete _minuta; delete _sekunda;
	}
	bool operator==(const Vrijeme& obj) const {
		return *_sat == *obj._sat && *_minuta == *obj._minuta && *_sekunda == *obj._sekunda;
	}
	int SumaSekundi() const {
		return *_sekunda + (*_minuta) * 60 + (*_sat) * 3600;
	}
	friend ostream& operator<<(ostream& COUT, const Vrijeme& obj) {
		COUT << *obj._sat << ":" << *obj._minuta << ":" << *obj._sekunda;
		return COUT;
	}
};

class Pogodak {
	Vrijeme _vrijemePogotka;
	char* _napomena;
public:
	Pogodak(Vrijeme vrijeme, const char* napomena) : _vrijemePogotka(vrijeme) {
		_napomena = GetNizKaraktera(napomena);
	}
	Pogodak(const Pogodak& obj) : _vrijemePogotka(obj._vrijemePogotka) {
		_napomena = GetNizKaraktera(obj._napomena);
	}
	Pogodak& operator=(const Pogodak& obj) {
		if (this != &obj) {
			delete[] _napomena;
			_napomena = GetNizKaraktera(obj._napomena);
			_vrijemePogotka = obj._vrijemePogotka;
		}
		return *this;
	}
	bool operator==(const Pogodak& obj) const {
		return strcmp(_napomena, obj._napomena) == 0 && _vrijemePogotka == obj._vrijemePogotka;
	}
	~Pogodak() {
		delete[] _napomena;
	}
	Vrijeme GetVrijemePogotka() const { return _vrijemePogotka; }
	const char* GetNapomena() const { return _napomena; }
	friend ostream& operator<<(ostream& COUT, const Pogodak& obj) {
		COUT << obj._vrijemePogotka << " -> " << obj._napomena;
		return COUT;
	}
};

class Igrac {
	static int _id;
	char* _ID;
	char* _imePrezime;
	vector<Pogodak> _pogoci;
public:
	Igrac(const char* imePrezime) {
		_imePrezime = GetNizKaraktera(imePrezime);
		string idstr = GenerisiID(_id++);
		_ID = GetNizKaraktera(idstr.c_str());
	}
	Igrac(const Igrac& obj) {
		_imePrezime = GetNizKaraktera(obj._imePrezime);
		_ID = GetNizKaraktera(obj._ID);
		_pogoci = obj._pogoci;
	}
	Igrac& operator=(const Igrac& obj) {
		if (this != &obj) {
			delete[] _ID; delete[] _imePrezime;
			_imePrezime = GetNizKaraktera(obj._imePrezime);
			_ID = GetNizKaraktera(obj._ID);
			_pogoci = obj._pogoci;
		}
		return *this;
	}
	bool operator==(const Igrac& obj) const {
		return strcmp(_ID, obj._ID) == 0;
	}
	void DodajPogodak(const Pogodak& pogodak) {
		_pogoci.push_back(pogodak);
	}
	~Igrac() {
		delete[] _ID;
		delete[] _imePrezime;
	}
	const char* GetImePrezime() const { return _imePrezime; }
	const char* GetID() const { return _ID; }
	const vector<Pogodak>& GetPogoci() const { return _pogoci; }
	friend ostream& operator<<(ostream& COUT, const Igrac& obj) {
		COUT << obj._ID << " -> " << obj._imePrezime << endl;
		for (const auto& p : obj._pogoci) COUT << "   " << p << endl;
		return COUT;
	}
};
int Igrac::_id = 1;

class Reprezentacija {
	Drzava _drzava;
	vector<Igrac> _igraci;
public:
	Reprezentacija(Drzava drzava) : _drzava(drzava) {}
	Reprezentacija(const Reprezentacija& obj) : _drzava(obj._drzava), _igraci(obj._igraci) {}
	Reprezentacija& operator=(const Reprezentacija& obj) {
		if (this != &obj) {
			_drzava = obj._drzava;
			_igraci = obj._igraci;
		}
		return *this;
	}
	void AddIgrac(const Igrac& igrac) {
		for (const auto& i : _igraci)
			if (i == igrac)
				throw exception("Igrac je vec dodan!");
		_igraci.push_back(igrac);
	}
	bool operator==(const Reprezentacija& other) const {
		return _drzava == other._drzava;
	}
	int GetBrojGolova() const {
		int ukupno = 0;
		for (const auto& i : _igraci) ukupno += i.GetPogoci().size();
		return ukupno;
	}
	~Reprezentacija() = default;
	Drzava GetDrzava() const { return _drzava; }
	vector<Igrac>& GetIgraci() { return _igraci; }
	const vector<Igrac>& GetIgraci() const { return _igraci; }
	friend ostream& operator<<(ostream& COUT, const Reprezentacija& obj) {
		COUT << obj._drzava;
		return COUT;
	}
};

mutex m;

class Prventstvo {
	Kolekcija<Reprezentacija, Reprezentacija, 20> _utakmice;
public:
	Prventstvo() = default;
	Prventstvo(const Prventstvo& obj) : _utakmice(obj._utakmice) {}
	Prventstvo& operator=(const Prventstvo& obj) {
		if (this != &obj) _utakmice = obj._utakmice;
		return *this;
	}

	void AddUtakmicu(const Reprezentacija& rep1, const Reprezentacija& rep2) {
		for (int i = 0; i < _utakmice.getTrenutno(); i++) {
			if ((rep1 == _utakmice.getElement1(i) && rep2 == _utakmice.getElement2(i)) ||
				(rep1 == _utakmice.getElement2(i) && rep2 == _utakmice.getElement1(i)))
				throw exception("Utakmica je vec dodana");
		}
		_utakmice.AddElement(rep1, rep2);
	}
	bool AddPogodak(Reprezentacija rep1, Reprezentacija rep2, const char* ID_ime, Pogodak pogodak) {




		for (int i = 0; i < _utakmice.getTrenutno(); i++)
		{
			if (rep1 == _utakmice.getElement1(i) && rep2 == _utakmice.getElement2(i)) {

				for (int j = 0; j < _utakmice.getElement1(i).GetIgraci().size(); j++)
				{
					if (strcmp(ID_ime, _utakmice.getElement1(i).GetIgraci()[j].GetID()) == 0 ||
						strcmp(ID_ime, _utakmice.getElement1(i).GetIgraci()[j].GetImePrezime()) == 0) {

						for (int k = 0; k < _utakmice.getElement1(i).GetIgraci()[j].GetPogoci().size(); k++)
						{
							if (pogodak == _utakmice.getElement1(i).GetIgraci()[j].GetPogoci()[k]) {
								return false;
							}
						}

						_utakmice.getElement1(i).GetIgraci()[j].DodajPogodak(pogodak);


						int brojGolovaIgraca = _utakmice.getElement1(i).GetIgraci()[j].GetPogoci().size();

						int brojGolovaRep1 = _utakmice.getElement1(i).GetBrojGolova();
						int brojGolovaRep2 = _utakmice.getElement2(i).GetBrojGolova();


						for (int l = 0; l < _utakmice.getElement1(i).GetIgraci().size(); l++)
						{

							string mail = _utakmice.getElement1(i).GetIgraci()[l].GetID();
							mail += "@euro2024.com";

							this_thread::sleep_for(chrono::seconds(2));
							thread t1(&Prventstvo::PosaljiMail, this, mail, pogodak.GetVrijemePogotka(), _utakmice.getElement1(i).GetIgraci()[j], brojGolovaIgraca, rep1, rep2, brojGolovaRep1, brojGolovaRep2);
							t1.join();

						}

						for (int l = 0; l < _utakmice.getElement2(i).GetIgraci().size(); l++)
						{

							string mail = _utakmice.getElement2(i).GetIgraci()[l].GetID();
							mail += "@euro2024.com";

							this_thread::sleep_for(chrono::seconds(2));
							thread t1(&Prventstvo::PosaljiMail, this, mail, pogodak.GetVrijemePogotka(), _utakmice.getElement1(i).GetIgraci()[j], brojGolovaIgraca, rep1, rep2, brojGolovaRep1, brojGolovaRep2);
							t1.join();

						}



						return true;
					}
				}

				for (int j = 0; j < _utakmice.getElement2(i).GetIgraci().size(); j++)
				{
					if (strcmp(ID_ime, _utakmice.getElement2(i).GetIgraci()[j].GetID()) == 0 ||
						strcmp(ID_ime, _utakmice.getElement2(i).GetIgraci()[j].GetImePrezime()) == 0) {

						for (int k = 0; k < _utakmice.getElement2(i).GetIgraci()[j].GetPogoci().size(); k++)
						{
							if (pogodak == _utakmice.getElement2(i).GetIgraci()[j].GetPogoci()[k]) {
								return false;
							}
						}


						_utakmice.getElement2(i).GetIgraci()[j].DodajPogodak(pogodak);



						int brojGolovaIgraca = _utakmice.getElement2(i).GetIgraci()[j].GetPogoci().size();

						int brojGolovaRep1 = _utakmice.getElement1(i).GetBrojGolova();
						int brojGolovaRep2 = _utakmice.getElement2(i).GetBrojGolova();


						for (int l = 0; l < _utakmice.getElement1(i).GetIgraci().size(); l++)
						{

							string mail = _utakmice.getElement1(i).GetIgraci()[l].GetID();
							mail += "@euro2024.com";

							this_thread::sleep_for(chrono::seconds(2));
							thread t1(&Prventstvo::PosaljiMail, this, mail, pogodak.GetVrijemePogotka(), _utakmice.getElement2(i).GetIgraci()[j], brojGolovaIgraca, rep1, rep2, brojGolovaRep1, brojGolovaRep2);
							t1.join();

						}

						for (int l = 0; l < _utakmice.getElement2(i).GetIgraci().size(); l++)
						{

							string mail = _utakmice.getElement2(i).GetIgraci()[l].GetID();
							mail += "@euro2024.com";


							this_thread::sleep_for(chrono::seconds(2));
							thread t2(&Prventstvo::PosaljiMail, this, mail, pogodak.GetVrijemePogotka(), _utakmice.getElement2(i).GetIgraci()[j], brojGolovaIgraca, rep1, rep2, brojGolovaRep1, brojGolovaRep2);
							t2.join();


						}



						return true;
					}
				}

			}
		}

	}

	////nakon svakog evidentiranog pogotka, svim igracima te utakmice (pod pretpostavkom da su validne email adrese sa ID - ovima igraca),
//    //u zasebnom thread-u, poslati email, u razmaku od 2 sekunde, sa sljedecim sadrzajem :
   ///*
   //To: ID#000-1@euro2024.com
   //From: info@euro2024.com
   //Subject: Informacija

   //Postovani,

   //U 20:35:16 sati igrac Jasmin Azemovic je zabiljezio svoj 1 pogodak na ovoj utakmici.
   //Trenutni rezultat je:

   //BOSNA_I_HERCEGOVINA 2 : 0 ENGLESKA

   //Puno srece u nastavku susreta.
   //Neka bolji tim pobijedi.
   //*/

	void PosaljiMail(string email, Vrijeme vrijeme, Igrac igrac, int brojGola, Reprezentacija rep1, Reprezentacija rep2, int brojGolova1, int BrojGolova2) {

		m.lock();

		cout << endl << "To: " << email << endl;
		cout << "From: info@euro2024.com" << endl;
		cout << "Subject: Informacija" << endl << endl;
		cout << "Postovani," << endl << endl;
		cout << "U " << vrijeme << " sati igrac " << igrac.GetImePrezime() << " je zabiljezio svoj " << brojGola << " pogodak na ovoj utakmici." << endl;
		cout << "Trenutni rezultat je:" << endl << endl;
		cout << rep1 << " " << brojGolova1 << " : " << BrojGolova2 << " " << rep2 << endl;
		cout << "Neka bolji tim pobijedi." << endl;


		m.unlock();

	}


	vector<Igrac*> operator () (Vrijeme vrijemeOD, Vrijeme vrijemeDo) {

		vector<Igrac*> igraci;





		for (int i = 0; i < _utakmice.getTrenutno(); i++)
		{
			for (int j = 0; j < _utakmice.getElement1(i).GetIgraci().size(); j++)
			{
				for (int k = 0; k < _utakmice.getElement1(i).GetIgraci()[j].GetPogoci().size(); k++)
				{
					if (_utakmice.getElement1(i).GetIgraci()[j].GetPogoci()[k].GetVrijemePogotka().SumaSekundi() > vrijemeOD.SumaSekundi() && _utakmice.getElement1(i).GetIgraci()[j].GetPogoci()[k].GetVrijemePogotka().SumaSekundi() < vrijemeDo.SumaSekundi()) {
						igraci.push_back(new Igrac(_utakmice.getElement1(i).GetIgraci()[j]));
					}

				}
			}

			for (int j = 0; j < _utakmice.getElement2(i).GetIgraci().size(); j++)
			{
				for (int k = 0; k < _utakmice.getElement2(i).GetIgraci()[j].GetPogoci().size(); k++)
				{
					if (_utakmice.getElement2(i).GetIgraci()[j].GetPogoci()[k].GetVrijemePogotka().SumaSekundi() > vrijemeOD.SumaSekundi() && _utakmice.getElement2(i).GetIgraci()[j].GetPogoci()[k].GetVrijemePogotka().SumaSekundi() < vrijemeDo.SumaSekundi()) {
						igraci.push_back(new Igrac(_utakmice.getElement2(i).GetIgraci()[j]));
					}

				}
			}

		}

		return igraci;


	}


	Kolekcija<Reprezentacija, Reprezentacija, 20>& GetUtakmice() {
		return _utakmice;
	}

	friend ostream& operator << (ostream& COUT, const Prventstvo& obj) {

		for (int i = 0; i < obj._utakmice.getTrenutno(); i++)
		{
			COUT << crt << obj._utakmice.getElement1(i) << " " << obj._utakmice.getElement1(i).GetBrojGolova() << " : " << obj._utakmice.getElement2(i).GetBrojGolova() << " " << obj._utakmice.getElement2(i) << crt;
		}

		for (int i = 0; i < obj._utakmice.getTrenutno(); i++)
		{
			for (int j = 0; j < obj._utakmice.getElement1(i).GetIgraci().size(); j++)
			{
				for (int k = 0; k < obj._utakmice.getElement1(i).GetIgraci()[j].GetPogoci().size(); k++)
				{
					COUT << obj._utakmice.getElement1(i).GetIgraci()[j].GetImePrezime() << endl;
				}
			}

			for (int j = 0; j < obj._utakmice.getElement2(i).GetIgraci().size(); j++)
			{
				for (int k = 0; k < obj._utakmice.getElement2(i).GetIgraci()[j].GetPogoci().size(); k++)
				{
					COUT << "                          " << obj._utakmice.getElement2(i).GetIgraci()[j].GetImePrezime() << endl;
				}
			}

		}

		return COUT;
	}

};
void main() {
	cout << PORUKA;
	cin.get();

	/*
	Globalna funkcija GenerisiID vraca ID igraca (format: ID#00-ID) na
   osnovu int vrijednosti proslijedjene
	kao parametar. Funkcija generise ID sa maksimalno 4 cifre, ne
   racunajuci ostale, podrazumijevane, znakove.
	Podrazumijeva se da ce uvijek biti proslijedjena validna int
   vrijednost.
	*/
	cout << GenerisiID(3) << endl;//treba vratiti ID#000-3
	cout << GenerisiID(14) << endl;//treba vratiti ID#00-14
	cout << GenerisiID(156) << endl;//treba vratiti ID#0-156
	cout << GenerisiID(1798) << endl;//treba vratiti ID#1798

	//Za validaciju ID-a koristiti funkciju ValidirajID koja treba, koristeci regex, osigurati postivanje osnovnih pravila
	//vezanih za format koja su definisana u prethodnom dijelu zadatka.
	if (ValidirajID("ID#000-3"))
		cout << "ID VALIDAN" << endl;
	if (ValidirajID("ID#0-156"))
		cout << "ID VALIDAN" << endl;
	if (!ValidirajID("ID#120-3"))
		cout << "ID NIJE VALIDAN" << endl;
	if (!ValidirajID("ID#00-02"))
		cout << "ID NIJE VALIDAN" << endl;
	int kolekcijaTestSize = 9;
	Kolekcija<int, int, 10> kolekcija1;
	for (int i = 0; i < kolekcijaTestSize; i++)
		kolekcija1.AddElement(i, i);//dodaje vrijednosti u kolekciju
	cout << kolekcija1 << crt;
	/* metoda InsertAt treba da doda vrijednosti drugog i treceg
   parametra na lokaciju koja je definisana prvim parametrom. Povratna
   vrijednost metode
	je objekat (pozivaoc metode, u konkretnom slucaju objekat
   kolekcija1) u okviru koga su, na definisanu lokaciju, dodati
   zahtijevani parametri.
	Nakon izvrsenja metode InsertAt, oba objekta, kolekcija1 i
   kolekcija2, bi trebali posjedovati sljedeci sadrzaj:
	10 10
	0 0
	1 1
	2 2
	* ....
	*/
	Kolekcija<int, int, 10> kolekcija2 = kolekcija1.InsertAt(0, 10, 10);
	cout << kolekcija2 << crt;
	/*Metoda RemoveRange prihvata lokacija OD i DO, te u tom opsegu
   uklanja sve elemente iz kolekcije. U slucaju da zahtijevani opseg ne
   postoji u kolekciji
	metoda treba baciti izuzetak. Na kraju, metoda treba da vrati
   pokazivac na novi objekat tipa kolekcija koji sadrzi samo uklonjene
   elemente*/
	Kolekcija<int, int, 10>* kolekcija3 = kolekcija1.RemoveRange(1, 3);
	cout << *kolekcija3 << endl;
	cout << kolekcija1 << crt;
	/*kolekcija3 bi trebala sadrzavati sljedece elemente:
	0 0
	1 1
	2 2
	dok bi kolekcija1 trebala sadrzavati sljedece elemente:
	10 10
	3 3
	4 4
	......
	*/
	kolekcija1 = *kolekcija3;
	cout << kolekcija1;
	Vrijeme
		prviPogodak201633(20, 16, 33),
		drugiPogodak202319(20, 23, 19),
		treciPogodak205108(20, 51, 8),
		cetvrtiPogodak210654(21, 6, 54);
	Igrac denis("Denis Music"), jasmin("Jasmin Azemovic"),
		goran("Goran Skondric"), adil("Adil Joldic");
	if (strcmp(denis.GetID(), "ID#000-1") == 0 && strcmp(jasmin.GetID(), "ID#000-2") == 0)
		cout << "ID se uspjesno generise!" << endl;
	Pogodak prviPogodak(prviPogodak201633, "podaci o prvom pogotku"),
		drugiPogodak(drugiPogodak202319, "podaci o drugom pogotku"),
		treciPogodak(treciPogodak205108, "podaci o trecem pogotku"),
		cetvrtiPogodak(cetvrtiPogodak210654, "podaci o cetvrtom pogotku");
	Reprezentacija BIH(BOSNA_I_HERCEGOVINA), ENG(ENGLESKA);
	BIH.AddIgrac(denis);
	BIH.AddIgrac(jasmin);
	ENG.AddIgrac(goran);
	ENG.AddIgrac(adil);
	try
	{
		//onemoguciti dodavanje istih igraca - provjeravati ID, baciti izuzetak
		BIH.AddIgrac(denis);
	}
	catch (exception& obj)
	{
		cout << obj.what();
	}
	Prventstvo euro2024;
	euro2024.AddUtakmicu(BIH, ENG);
	try
	{
		//onemoguciti ponovne susrete drzave tokom istog prvenstva, baciti izuzetak
		euro2024.AddUtakmicu(BIH, ENG);
	}
	catch (exception& obj)
	{
		cout << obj.what();
	}
	//omoguciti dodavanje pogotka po ID-u ili imenu i prezimenu
	if (euro2024.AddPogodak(BOSNA_I_HERCEGOVINA, ENGLESKA, "ID#000-1", prviPogodak))
		cout << "Pogodak uspjesno dodat" << endl;
	//onemoguciti dodavanje istih pogodaka
	if (!euro2024.AddPogodak(BOSNA_I_HERCEGOVINA, ENGLESKA, "Denis Music", prviPogodak))
		cout << "Pogodak NIJE uspjesno dodat" << endl;
	if (euro2024.AddPogodak(BOSNA_I_HERCEGOVINA, ENGLESKA, "ID#000-2", drugiPogodak))
		cout << "Pogodak uspjesno dodat" << endl;
	if (euro2024.AddPogodak(BOSNA_I_HERCEGOVINA, ENGLESKA, "Jasmin Azemovic", treciPogodak))
		cout << "Pogodak uspjesno dodat" << endl;
	if (euro2024.AddPogodak(BOSNA_I_HERCEGOVINA, ENGLESKA, "Goran Skondric", cetvrtiPogodak))
		cout << "Pogodak uspjesno dodat" << endl;
	//nakon svakog evidentiranog pogotka, svim igracima te utakmice (pod pretpostavkom da su validne email adrese sa ID - ovima igraca),
	//u zasebnom thread-u, poslati email, u razmaku od 2 sekunde, sa sljedecim sadrzajem :
	/*
	To: ID#000-1@euro2024.com
	From: info@euro2024.com
	Subject: Informacija
	Postovani,
	U 20:35:16 sati igrac Jasmin Azemovic je zabiljezio svoj 1
   pogodak na ovoj utakmici.
	Trenutni rezultat je:
	BOSNA_I_HERCEGOVINA 2 : 0 ENGLESKA
	Puno srece u nastavku susreta.
	Neka bolji tim pobijedi.
	*/
	//ispisuje detaljnije informacije o susretu, kako je navedeno u narednom ispisu
	cout << euro2024;
	/*
	-------------------------------------------
	BOSNA_I_HERCEGOVINA 3 : 1 ENGLESKA
	-------------------------------------------
	Denis Music Goran Skondric
	Jasmin Azemovic
	Jasmin Azemovic
	-------------------------------------------
	*/
	//vraca sve igrace koji su na takmicenju postigli pogodak u vremenu koje se nalazi izmedju proslijedjenih vrijednosti
	vector<Igrac*> igraci = euro2024(Vrijeme(20, 15, 15), Vrijeme(20, 24, 15));
	for (size_t i = 0; i < igraci.size(); i++)
		cout << igraci[i]->GetImePrezime() << endl;
	cin.get();
	system("pause>0");
}
