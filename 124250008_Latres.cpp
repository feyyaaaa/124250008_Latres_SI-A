#include <iostream>
#include <cstdlib>
#include <iomanip>

using namespace std;

//data karyawan
struct Karyawan {
	int nip;
	string nama;
	string divisi;
	string status;
};

//PTB
struct Node {
	Karyawan data;
	Node *anak_kiri;
	Node *anak_kanan;
	
	Node(Karyawan k) {
		data = k;
		anak_kiri = nullptr;
		anak_kanan = nullptr;
	}
};

//fungsi insert BST
void insert(Node*& root, Karyawan karyawan_baru){
	if (root == nullptr) {
		root = new Node(karyawan_baru);
		cout << "Data karyawan berhasil ditambahkan" << endl;
		return;
	}

	if (karyawan_baru.nip < root->data.nip) {
		insert(root->anak_kiri, karyawan_baru);
	}else if(karyawan_baru.nip > root->data.nip) {
		insert(root->anak_kanan, karyawan_baru);
	} else {
		cout << "NIP sudah terdaftar!" << endl;
	}
}

// fungsi cari karyawan
Node* search(Node* root, int nip_cari) {
	if (root == nullptr || root->data.nip == nip_cari) {
		return root;
	}
	if (nip_cari < root->data.nip) {
		return search(root->anak_kiri, nip_cari);
	}else{
		return search(root->anak_kanan, nip_cari);
	}
}

//cari node w nilai minimum
Node* findMin(Node* root) {
	while (root && root->anak_kiri != nullptr) {
	root = root->anak_kiri;
	}
	return root;
}

//hapus node BST
Node* hapusNode(Node* root, int nip_hapus) {
	if (root == nullptr) {
		return nullptr;
	}
	
	if (nip_hapus < root->data.nip) {
		root->anak_kiri = hapusNode(root->anak_kiri, nip_hapus);
	}else if(nip_hapus > root->data.nip) {
		root->anak_kanan = hapusNode(root->anak_kanan, nip_hapus);
	}else{
		if (root->anak_kiri == nullptr) { //find node
			Node* temp = root->anak_kanan;
			delete root;
			return temp;
		}else if (root->anak_kanan == nullptr) {
			Node* temp = root->anak_kiri;
			delete root;
			return temp;
		}
		Node* temp = findMin(root->anak_kanan);
		root->data = temp->data;
		root->anak_kanan = hapusNode(root->anak_kanan, temp->data.nip);
	}
	return root;
}

//inorder traversal
void inorder(Node* root) {
	if (root == nullptr) 
	return;
	
	inorder(root->anak_kiri);
	cout << root->data.nip << "\t" << root->data.nama << "\t" << root->data.divisi << "\t" <<  root->data.status << endl;
	inorder(root->anak_kanan);
	
}

//menampilakn semua karyawan
void tampilSemuaKaryawan(Node* root) {
	if(root == NULL) {
		return;
	}
	tampilSemuaKaryawan(root->anak_kiri);
	
	   cout << left << setw(10) << root->data.nip 
			<< setw(20) << root->data.nama 
			<< setw(20) << root->data.divisi 
			<< setw(15) << root->data.status << endl;
			
	   tampilSemuaKaryawan(root->anak_kanan);
}		

//STACK = UNDO
#define MAX_STACK 100

struct Aksi {
	string jenis; //jenis cuti mulai,selesai, antri
	int nip;
};

struct Stack {
	Aksi data[MAX_STACK];
	int top;
	
	Stack() {
		top = -1;
	}
	bool isEmpty () { //
		return top == -1;
	}
	bool isFull() {
		return top == MAX_STACK -1;
	}
	void push(Aksi a) {
		if (isFull()) {
			cout << "Stack penuh!" << endl;
			return;
		}
		top++;
		data[top] = a;
	}
	
	Aksi pop() {
		Aksi aksiKosong;
		aksiKosong.jenis = " ";
		aksiKosong.nip = -1;
		
		if (isEmpty()) {
			return aksiKosong;
		}
		Aksi temp = data[top];
		top--;
		return temp;
	}

	void clear() {
		top = -1;
	}
};

//QUEUE buat antrian cuti 
struct NodeQueue {
	int nip;
	NodeQueue* next;
	
	NodeQueue (int n) {
		nip = n;
		next = nullptr;
	}
};

struct Queue {
	NodeQueue* depan;
	NodeQueue* belakang;
	
	Queue() {
		depan = nullptr;
		belakang = nullptr;
	}
	bool isEmpty() {
		return depan == nullptr;
	}

void enqueue(int nip) {
	NodeQueue* baru = new NodeQueue(nip);
	if (isEmpty()) {
		depan = baru;
		belakang = baru;
	}else{
		belakang->next = baru;
		belakang = baru;
	}
}

	int dequeue() {
		if(isEmpty())
		return -1;
		
		NodeQueue* temp = depan;
		int nip = temp->nip;
		depan = depan->next;
		
		if(depan == nullptr) {
			belakang = nullptr;
		}
		delete temp;
		return nip;
	}

	int peekDepan(){ //
		if (isEmpty()) return -1;
		return depan->nip;
	}

void tampil(Node* root_bst) {
	if (isEmpty ()) {
		cout << "Antrian kosong" << endl;
		return;
	}
	
	NodeQueue* bantu = depan;
	while (bantu != nullptr) {
		Node* karyawan = search(root_bst, bantu->nip);
		if(karyawan != nullptr) {
			cout << karyawan->data.nama << " menunggu giliran cuti" << endl;
		}
		bantu = bantu->next;
	}
}

void kosongkan(){
	while (!isEmpty()) {
		dequeue();
	}
}
};


//SISTEM UTAMA 
class SistemCuti {
	private:
		Node* root_bst;
		Stack stack;
		Queue antrian;
		
	public:
	SistemCuti() {
		root_bst = nullptr;
	}
	
//1. tambah kryw
void tambahKaryawan(){
	int jumlah;
	cout << "=====================================" << endl;
	cout << "           TAMBAH KARYAWAN           " << endl;
	cout << "=====================================" << endl;
	cout << "Mau input berapa karyawan? ";
	cin >> jumlah;
	cin.ignore();
	
	for (int i = 0; i<jumlah; i++){
		Karyawan k;
	cout << "\nData Karyawan ke-" << i+1 << endl;
	cout << "Masukkan NIP: ";
	cin >> k.nip;
	cin.ignore();
	cout << "Masukkan Nama: ";
	getline (cin, k.nama);
	cout << "Masukkan Divisi: ";
	getline(cin, k.divisi);
	k.status = "Tidak Cuti";
	
	insert(root_bst, k);
}
	cout << "\nData berhasil ditambahkan! " << endl;
}

// 2. Tampil Karyawan
void tampilKaryawan() {
	if (root_bst == NULL) {
		cout << "Belum ada data karyawan!" << endl;
		return; 
	}
	cout << "============================================================" << endl;
	cout << "                     DAFTAR KARYAWAN                        " << endl;
	cout << "============================================================" << endl;
	  
	cout << left << setw(10) << "NIP" << setw(20) << "Nama" << setw(20) << "Divisi" << setw(15) << "status" << endl;
	cout << "------------------------------------------------------------"<< endl;
	   tampilSemuaKaryawan(root_bst);
}
    
//3.pengajuan cuti
void pengajuanCuti() {
	int nip;
	cout << "Masukkan NIP karyawan: ";
	cin >> nip;
	
	Node* node_karyawan = search(root_bst, nip);
	
	if(node_karyawan == NULL ) {
		cout << "karyawan tidak ditemukan!" << endl;
		return;
	}
	
	//KALO tidak cuti jadi cuti
	if (node_karyawan->data.status == "Tidak Cuti") {
		node_karyawan->data.status = "Cuti";

		Aksi a;
		a.jenis = "cuti_mulai";
		a.nip = nip;
		stack.push(a);
		cout << "Pengajuan cuti berhasil" << endl;
	}else{
		antrian.enqueue(nip);
		Aksi a;
		a.jenis = "cuti_antri";
		a.nip = nip;
		stack.push(a);
		cout << "Karyawan sedang cuti, pengajuan masuk ke dalam antrian " << endl;
	}
}

//4. seleesai cuti
void selesaiCuti() {
	int nip;
	cout << "Masukkan NIP karyawan: ";
	cin >> nip;
	
	Node* node_karyawan = search(root_bst, nip);
	if(node_karyawan == nullptr ) {
		cout << "karyawan tidak ditemukan" << endl;
		return;
	}
	if(node_karyawan->data.status == "Cuti") {
		node_karyawan->data.status = "Tidak Cuti";
		Aksi a;
		a.jenis = "cuti_selesai";
		a.nip = nip;
		stack.push(a);
		cout << "Cuti berhasil diselesaikan" << endl;
		
		//antrian klo ada 
		if (!antrian.isEmpty()) {
			int nextNip = antrian.dequeue();
                Node* nextKaryawan = search(root_bst, nextNip);
                if (nextKaryawan != nullptr) {
                    nextKaryawan->data.status = "Cuti";
                    cout << "Pengajuan cuti berikutnya langsung diproses dari antrian" << endl;
                }
            }
        } else {
            cout << "Karyawan sedang tidak cuti" << endl;
		}
    }
	


//5.hapus karyawan
void hapusKaryawan () {
	int nip;
	cout << "masukkan NIP karyawan yang akan dihapus: ";
	cin >> nip;
	
	Node* node_karyawan = search(root_bst, nip);
	if (node_karyawan == nullptr ) {
		cout << "karyawan tidak ditemukan!" << endl;
		return;
	}
	
	//hapus dari antrian > kalo ada
	Queue antrianBaru;
	while (!antrian.isEmpty()){
		int antrianNip= antrian.dequeue();
		if(antrianNip != nip) {
			antrianBaru.enqueue(antrianNip);
		}
	}
	while (!antrianBaru.isEmpty()) {
		antrian.enqueue(antrianBaru.dequeue());
	}
	root_bst = hapusNode(root_bst, nip);
	cout << "Data karyawan berhasil dihapus" << endl;
}


//6.undo
void undo(){
    if(stack.isEmpty()) {
        cout << "Tidak ada aksi untuk di undo" << endl;
        return;  // <-- UBAH: tambah titik koma
    }
    
    Aksi a = stack.pop();
    Node* node_karyawan = search(root_bst, a.nip);
    
	if(a.jenis == "cuti_mulai") {
		if(node_karyawan != nullptr) {
			node_karyawan->data.status = "Tidak Cuti";
			cout << "Undo: status cuti karyawan dibatalkan" << endl;
		} else {
			cout << "Karyawan sudah dihapus, undo gagal" << endl;
		}
	} 
    
else if(a.jenis == "cuti_selesai") {
    if(node_karyawan != nullptr) {
        node_karyawan->data.status = "Cuti";
        cout << "Undo: status cuti karyawan dikembalikan menjadi cuti" << endl;
    } else {
        cout << "Karyawan sudah dihapus, undo gagal" << endl;
    }
}    
    else if (a.jenis == "cuti_antri") {
        Queue antrianBaru;
        bool ditemukan = false;
        
        while(!antrian.isEmpty()) {
            int current = antrian.dequeue();
            if(current != a.nip || ditemukan) {
                antrianBaru.enqueue(current);
            } else if(current == a.nip && !ditemukan) {
                ditemukan = true;
            }
        } 
        
        while (!antrianBaru.isEmpty()) {
            antrian.enqueue(antrianBaru.dequeue());
        }
        
        if(!ditemukan) {
            cout << "Tidak menemukan antrian untuk di-undo" << endl;
        } else {
            cout << "Undo: pengajuan antrian cuti dibatalkan" << endl;  // <-- UBAH: pindah ke sini
        }
    }  
}  


//7.tampil antrian
void tampilAntrian() {

	if(antrian.isEmpty()) {
		cout << "Antrian kosong" << endl;
		return;
	}

	antrian.tampil(root_bst);
}
};


	
//MENU UTAMA
int main() {
	SistemCuti sistem;
	int pilihan;

	do { 
		system("cls"); //bersihin layar
		cout << "\n==============================================" << endl;
		cout << "|           MAKEUP AND SKINCARE SYUDUDU      |" << endl;
		cout << "|                   CEO NAJASYI              |";
		cout << "\n==============================================" << endl;
		cout << "\n==================== MENU ====================" << endl;
		cout << "1. Tambah Karyawan" << endl;
		cout << "2. Tampil Karyawan" << endl;
		cout << "3. Pengajuan Cuti" << endl;
		cout << "4. Selesai Cuti" << endl;
		cout << "5. Hapus Karyawan" << endl;
		cout << "6. Undo" << endl;
		cout << "7. Tampil Antrian" << endl;
		cout << "8. Keluar" << endl;
		cout << "==============================================" << endl;
		cout << "Pilih menu (1-8): ";
		cin >> pilihan;
		
		if(cin.fail()) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Masukkan angka 1-8!" << endl;
			system("pause");
			continue;
		}
		
		if (pilihan < 1 || pilihan > 8) {
			cout << "Masukkan angka 1-8!" << endl;
			system("pause");
			continue;
		}
		
		switch (pilihan) {
			case 1:
				system("cls");
				sistem.tambahKaryawan();
				break;
			case 2:
				system("cls");
				sistem.tampilKaryawan();
				break;
			case 3:
				sistem.pengajuanCuti();
				break;
			case 4:
				system("cls");
				sistem.selesaiCuti();
				break;
			case 5:
				system("cls");
				sistem.hapusKaryawan();
				break;
			case 6: 
				sistem.undo();
				break;
			case 7: 
				sistem.tampilAntrian();
				break;
			case 8:
				system("cls");
				cout << "\nTerimakasih telah menggunakan sistem ini." << endl;
				cout << "Keluar dari sistem." << endl;
				break;
			default:
			cout << "Pilihan tidak valid! silahkan pilih angka 1-8 " << endl;
		}
	system("pause"); 
	system("cls");
	} while (pilihan != 8);

	}

	

		
		
		
	


