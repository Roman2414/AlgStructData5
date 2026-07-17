#include <Windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <stack>
using namespace std;
static int countFly;                //Общее количество запросов
static int countReqPlaneinUp;       //Количество запросов на взлет
static int countReqPlaneinDown;     //Количество запросов на посадку
static int countAdoptedPlaneinUp = 0;   //Количество принятых запросов на взлет
static int countAdoptedPlaneinDown = 0; //Количество принятых запросов на посадку
static int countDevPlaneInUp;       //Количество отклоненных запросов на взлет
static int countDevPlaneInDown;     //Количество отклоненных запросов на посадку
static int countPlaneFlyUp = 0;         //Количество взлетевших самолетов
static int countPlaneFlyDown = 0;       //Количество приземлившихся самолетов
static int countPlaneinQueueUp;     //Количество самолетов оставшихся в очереди на взлет
static int countPlaneinQueueDown;   //Количество самолетов оставшихся в очереди на посадку
static int avarageReqinUp;          //Среднее количество поступивших запрсов на взлет
static int avarageReqinDown;        //Среднее количество поступивших запрсов на посадку
template<typename T>
class Node {
public:
    int key;
    T data;
    Node* right;
    Node* left;
    Node(int key = 0, T data = T(), Node* right = nullptr, Node* left = nullptr) {
        this->key = key;
        this->data = data;
        this->right = right;
        this->left = left;
    }
};
template<typename T>
class BinaryTree {
private:
    //Корень дерева
    Node<T>* root;
    //Вектор для хранения элементов дерева после различных обходов
    vector<Node<T>*> massive;
    //Рекурсивная функция поиска элемента дерева по ключу
    Node<T>* search(Node<T>* item, int key) {
        if (key == item->key)
            return item;
        if (key < item->key)
            search(item->left, key);
        if (key > item->key)
            search(item->right, key);
    }
    //Рекурсивная функция вставки элемента в дерево
    void insert(Node<T>* item, int key, T data);
    //Рекурсивная функция удаления элемента дерева
    void delete_item(Node<T>* &item, int key);
    //Рекурсивная функция симметричного обхода дерева
    void sym_traversal(Node<T>* item);
    //Рекурсивная фукнция обхода дерева в глубину
    void deep_traversal(Node<T>* item);
    //Рекурсивный обход в глубину как в методичке
    void newDeep_traversal(Node<T>* item);
    //Рекурсивная функция удаления всех элементов дерева
    void delete_tree(Node<T>* item);
public:

    BinaryTree() {
        root = nullptr;
    }
    BinaryTree(Node<T>* root) {
        this->root = root;
    }
    Node<T>* search(int key)       //Поиск элемента
    {
        if (isEmpty() == nullptr) {
            cout << "Дерево пусто" << endl;
            return nullptr;
        }
        return search(root, key);
    }
    Node<T>* Min(Node<T>* item)   //Поиск минимального листа
    {
        if (item->left== nullptr)
            return item;
        Min(item->left);
    }
    Node<T>* Max(Node<T>* item)    //Поиск максимального листа
    {
        if (item->right == nullptr)
            return item;
        Max(item->right);
    }
    //Добавление элемента
    void insert(int key, T data);
    //Удаление элемента
    void delete_item(int key);
    //Обход в ширину 
    void width_traversal();
    //Обход в глубину
    void sym_traversal();
    //Симметричный обход
    void deep_traversal();
    //Обход в глубину как в методичке
    void newDeep_traversal();
    //Удаление дерева
    void delete_tree();
    //Проверка на пустоту
    bool isEmpty();
    //Копирование дерева
    void copy_tree(BinaryTree& tree);
    //Вывод массива элементов дерева
    vector<T> cout_massive();
    Node<T>* Get_root() { return root; }
    //Вывод на экран
    void Display();
    friend void EXS2(BinaryTree<string> &tree);
    friend void EXS3(BinaryTree<string> &tree);
};
template<typename T>
void BinaryTree<T>::Display() {
    if (root == nullptr)
        cout << "Дерево пустое";
    for (int i = 0; i < massive.size(); i++) {
        cout << massive[i]->data << endl;
    }
}
template<typename T>
vector<T> BinaryTree<T>::cout_massive() {
    vector<T> mas;
    for (int i = 0; i < massive.size(); i++) {
        mas.push_back(massive[i]->data);
    }
    return mas;
}
template<typename T>
void BinaryTree<T>::newDeep_traversal() {
    massive.clear();
    newDeep_traversal(root);
}
template<typename T>
void BinaryTree<T>::newDeep_traversal(Node<T>* item) {
    if (item == nullptr)
        return;
    newDeep_traversal(item->left);
    newDeep_traversal(item->right);
    massive.push_back(item);
}
template<typename T>
void BinaryTree<T>::sym_traversal(Node<T>* item) {
    if (item == nullptr)
        return;
    sym_traversal(item->left);
    massive.push_back(item);
    sym_traversal(item->right);
}
template<typename T>
void BinaryTree<T>::deep_traversal(Node<T>* item) {
    if (item == nullptr)
        return;
    massive.push_back(item);
    deep_traversal(item->left);
    deep_traversal(item->right);
}
template<typename T>
void BinaryTree<T>::delete_tree(Node<T>* item) {
    if (item == nullptr)
        return;
    delete_tree(item->left);
    delete_tree(item->right);
    delete item;
}
template<typename T>
void BinaryTree<T>::width_traversal()
{
    massive.clear();
    Node<T>* temp = root;
    int i = 1;
    massive.push_back(root);
    while (temp != nullptr) {
        if (temp->left != nullptr)
            massive.push_back(temp->left);
        if (temp->right != nullptr)
            massive.push_back(temp->right);
        temp = nullptr;
        if (i != massive.size()) {
            temp = massive[i];
            i++;
        }
    }
}
template<typename T>
void BinaryTree<T>::sym_traversal()
{
    massive.clear();
    sym_traversal(root);
}
template<typename T>
void BinaryTree<T>::deep_traversal() {
    massive.clear();
    deep_traversal(root);
}
template<typename T>
void BinaryTree<T>::delete_tree() {
    if (isEmpty()) {
        cout << "Дерево пустое" << endl;
        return;
    }
    massive.clear();
    delete_tree(root);
    root = nullptr;
}
template<typename T>
void BinaryTree<T>::copy_tree(BinaryTree& tree) {
    width_traversal();
    for (int i = 0; i < massive.size(); i++) {
        tree.insert(massive[i]->key, massive[i]->data);
    }
}
template<typename T>
bool BinaryTree<T>::isEmpty() {
    if (root == nullptr)
        return true;
    return false;
}
template<typename T>
void BinaryTree<T>::delete_item(Node<T>* &item, int key) {
    Node<T>* temp;
    if(key==item->key){
        if(item->left!=nullptr&&item->right!=nullptr){
            temp = Min(item->right);
            item->key = temp->key;
            item->data = temp->data;
            delete_item(item->right, temp->key);
            return;
        }
        else if(item->left!=nullptr||item->right!=nullptr){
            temp = item;
            if(item->left!=nullptr){
                item = item->left;
                delete temp;
            }
            else {
                item = item->right;
                delete temp;
            }
            return;
        }
        else {
            item = nullptr;
            return;
        }
    }
    if(key<item->key){
        delete_item(item->left, key);
        return;
    }
    if (key > item->key) {
        delete_item(item->right, key);
    }
}
template<typename T>
void BinaryTree<T>::insert(Node<T>* item,int key, T data) {
    if(key<item->key){
        if (item->left == nullptr)
            item->left = new Node<T>(key, data);
        else
            insert(item->left, key, data);
    }
    else{
        if (item->right == nullptr)
            item->right = new Node<T>(key, data);
        else
            insert(item->right, key, data);
    }
}
template<typename T>
void BinaryTree<T>::insert(int key,T data) {
    if (isEmpty()) {
        root = new Node<T>(key, data);
        return;
    }
    insert(root, key, data);
}
template<typename T>
void BinaryTree<T>::delete_item(int key) {
    if (isEmpty()) {
        cout << "Дерево пусто" << endl;
        return;
    }
    delete_item(root, key);
}
class Time {
    int minut, hour;
    int pastTime = 0;
public:
    void setMinut(int minut) { this->minut = minut; }
    void setHour(int hour) { this->hour = hour; }
    void add_time(int minut) {
        int count = hour * 60 + this->minut + minut;
        hour = count / 60;
        this->minut = count % 60;
        pastTime += minut;
    }
    int ChangeInMinute() {
        return hour * 60 + minut;
    }
    void cout_display() {
        if (minut < 10) {
            string minute_string;
            minute_string = "0" + to_string(minut);
            cout << hour << ":" << minute_string;
            return;
        }
        cout << hour << ":" << minut;
        return;
    }
    int GetPast() { return pastTime; }
};
class Plane {
    int number;             //Номер самолета
    string NameCity;        //Место отправления/прибытия
    Time time;              //Время отправления/прибытия
public:
    Plane() { }
    Plane(Time time,string city = "", int number = 0) {
        this->NameCity = city;
        this->number = number;
        this->time = time;
    }
    void ChangeTime(int count) {
        time.add_time(count);
    }
    int get_Number() { return number; }
    string get_NameCity() { return NameCity; }
    Time getTime() { return time; }
};
class Runway {
    BinaryTree<Plane> PlaneUp;                  //Дерево на взлет
    BinaryTree<Plane> PlaneDown;                //Дерево на посадку
    BinaryTree<Plane> QueuePlaneInUp;           //Дерево в очередь на взлет
    vector<Plane> V_PlaneUp;                    //Вектор самолетов на взлте
    vector<Plane> V_PlaneDown;                  //Вектор самолетов на посадку
    vector<Plane> V_QueuePlaneInUp;             //Вектор самолетов в очереди на взлет
    Plane pop_plane;
    int MaxCountPlaneUp;                        //Максимальное кол-во самолетов в очереди на взлет
    int MaxCountPlaneDown;                      //Максимальное кол-во самолетов в очереди на посадку
    int SpeedCountaitrplane;                    //Кол-во прилетающих и взлетающих самолетов
    int numberPlane = 1;                        //Индивидульаный номер самолета
    Time time;
    bool fistPlay = false;
    bool statusPlane;
public:
    Runway() {
        cout << "Введите максимальное кол-во самолётов в очереди на взлёт: ";
        cin >> MaxCountPlaneUp;
        cout << "Введите максимальное кол-во самолётов в очереди на посадку: ";
        cin >> MaxCountPlaneDown;
        cout << "Введите предполагаемое число прилетающих и взлетающих самолётов в единицу времени: ";
        cin >> SpeedCountaitrplane;
        time.setHour(12);
        time.setMinut(00);
    }
    //Вывод в консоль очереди на взлет и посадку
    void Display() {
        system("cls");
        cout << "Время запроса\t|\tНомер\t|\tМаршрут\t\t\t|\t\tСтатус" << endl;
        cout << "-------------------------------------------------------------------------------------" << endl;
        for (int i = 0; i < V_PlaneDown.size(); i++) {
            V_PlaneDown[i].getTime().cout_display();
            cout << "\t\t|\t№T0" << V_PlaneDown[i].get_Number() << "\t|\t" << V_PlaneDown[i].get_NameCity() << " - Астрахань \t|\t" << "В очереди на посадку." << endl;
            cout << "-------------------------------------------------------------------------------------" << endl;
        }
        for (int i = 0; i < V_PlaneUp.size(); i++) {
            V_PlaneUp[i].getTime().cout_display();
            cout << "\t\t|\t№T0" << V_PlaneUp[i].get_Number() << "\t|\t" << V_PlaneUp[i].get_NameCity() << " - Астрахань \t|\t" << "В очереди на взлет." << endl;
            cout << "-------------------------------------------------------------------------------------" << endl;
        }
        cout << "|";
        time.cout_display();
        if (statusPlane)
            cout << ". Самолет №T0" << pop_plane.get_Number() << " Астрахань - " << pop_plane.get_NameCity() << " совершил взлет." << "\t\t\t\t|" << endl;
        else
            cout << ". Самолет №T0" << pop_plane.get_Number() << " " << pop_plane.get_NameCity() << " - Астрахань совершил посадку." << "\t\t\t\t|" << endl;
        cout << "-------------------------------------------------------------------------------------" << endl;
        countPlaneinQueueDown = V_PlaneDown.size();
        countPlaneinQueueUp = V_PlaneUp.size();
        fistPlay = true;

    }
    void AddPlane() {
        int countPlaneUp;
        int countPlaneDown;
        string namaCity[]{ "Москва","Токио","Найроби","Рио","Берлин","Денвер","Хельсинки",
                            "Стокгольм", "Осло","Лиссабон","Манила", "Палермо","Богота","Марсель" };
        random_device rd;
        mt19937 gen(rd());
        poisson_distribution<> rnd(SpeedCountaitrplane);
        countPlaneUp = rnd(gen);
        countPlaneDown = rnd(gen);
        if (MaxCountPlaneDown == 0)
            countPlaneDown = 0;
        if (MaxCountPlaneUp == 0)
            countPlaneUp = 0;
        countFly = countFly + countPlaneUp + countPlaneDown;
        countReqPlaneinUp += countPlaneUp;
        countReqPlaneinDown += countPlaneDown;

        for (int i = 0; i < countPlaneUp; i++) {
            PlaneUp.sym_traversal();
            V_PlaneUp = PlaneUp.cout_massive();
            if (V_PlaneUp.size() < MaxCountPlaneUp) {
                countAdoptedPlaneinUp++;
                Plane plane(time,namaCity[rand() % 14], numberPlane);
                PlaneUp.insert(plane.getTime().ChangeInMinute(), plane);
                numberPlane++;
            }
            else {
                Plane plane(time,namaCity[rand() % 14], numberPlane);
                QueuePlaneInUp.insert(plane.getTime().ChangeInMinute(), plane);
                numberPlane++;
            }
        }
        for (int i = 0; i < countPlaneDown; i++) {
            PlaneDown.sym_traversal();
            V_PlaneDown = PlaneDown.cout_massive();
            if (V_PlaneDown.size() < MaxCountPlaneDown) {
                countAdoptedPlaneinDown++;
                Plane plane(time, namaCity[rand() % 14], numberPlane);
                PlaneDown.insert(plane.getTime().ChangeInMinute(), plane);
                numberPlane++;
            }
            else {
                Plane plane(time,namaCity[rand() % 14], numberPlane);
                numberPlane++;
                if (fistPlay) {
                    time.cout_display();
                    cout << ". Самолет №T0" << plane.get_Number() << " " << plane.get_NameCity() << "-Астрахань " << "отправлен в другой аэропорт." << endl;
                }
                Sleep(1000);
            }
        }
        if (fistPlay)
            time.add_time(5);
    }
    void changeQueueInUp() {
        if (V_QueuePlaneInUp.size() != 0) {
            for (int i = 0; i < V_QueuePlaneInUp.size() && V_PlaneUp.size() < MaxCountPlaneUp; i++) {
                Plane plane = V_QueuePlaneInUp[0];
                QueuePlaneInUp.delete_item(QueuePlaneInUp.Min(QueuePlaneInUp.Get_root())->key);
                PlaneUp.insert(plane.getTime().ChangeInMinute(), plane);
                PlaneUp.sym_traversal();
                V_PlaneUp = PlaneUp.cout_massive();
                QueuePlaneInUp.sym_traversal();
                V_QueuePlaneInUp = QueuePlaneInUp.cout_massive();
            }
        }
        time.add_time(10);
    }
    int mainProcces() {
        if (!PlaneDown.isEmpty()) {
            countPlaneFlyDown++;
            pop_plane = PlaneDown.Min(PlaneDown.Get_root())->data;
            PlaneDown.delete_item(PlaneDown.Min(PlaneDown.Get_root())->key);
            time.add_time(15);
            statusPlane = false;
            return 0;
        }
        if (!PlaneUp.isEmpty()) {
            countPlaneFlyUp++;
            pop_plane = PlaneUp.Min(PlaneUp.Get_root())->data;
            PlaneUp.delete_item(PlaneUp.Min(PlaneUp.Get_root())->key);
            time.add_time(15);
            statusPlane = true;
            return 0;
        }
    }
    bool GetTime(int interval) {
        if (time.GetPast() > interval)
            return false;
        return true;
    }
};
void EXS2(BinaryTree<string> &tree) {
    Node<string>* temp = tree.Get_root();
    Node<string>* parent;
    string answer;
    while (temp->left != nullptr || temp->right != nullptr) {
        cout << temp->data << endl;
        cin >> answer;
        if (answer == "Да") {
            temp = temp->left;
        }
        if (answer == "Нет") {
            temp = temp->right;
        }
    }
    cout << "Решение:" << temp->data << endl;
}
void EXS3(string postfix) {
    vector<string> postfix_split;
    double result=0;
    string element;
    for (int i = 0; i < postfix.size(); i++) {
        if (postfix[i] == '+' || postfix[i] == '-' || postfix[i] == '/' || postfix[i] == '*') {
            element += postfix[i];
            postfix_split.push_back(element);
            element = "";
        }
        if (postfix[i] == '#') {
            for (i++; isdigit(postfix[i]); i++)
                element = element + postfix[i];
            postfix_split.push_back(element);
            element = "";
            i--;
        }
    }
    stack<Node<string>*> stack;
    for (int i = 0; i < postfix_split.size(); i++) {
        if (postfix_split[i] == "+" || postfix_split[i] == "-" || postfix_split[i] == "/" || postfix_split[i] == "*") {
            Node<string>* first = stack.top();
            stack.pop();
            Node<string>* second = stack.top();
            stack.pop();
            stack.push(new Node<string>(0, postfix_split[i], first, second));
        }
        else {
            stack.push(new Node<string>(0, postfix_split[i]));
        }
    }
    Node<string>* root = stack.top();
    stack.pop();
    BinaryTree<string> tree(root);
    tree.sym_traversal();
    postfix_split = tree.cout_massive();
    result = stoi(postfix_split[0]);
    for (int i = 1; i < postfix_split.size(); i++) {
        if (postfix_split[i] == "+" || postfix_split[i] == "-" || postfix_split[i] == "/" || postfix_split[i] == "*") {
            element = postfix_split[i];
        }
        else {
            if (element == "+")
                result += stoi(postfix_split[i]);
            if(element=="-")
                result -= stoi(postfix_split[i]);
            if(element=="/")
                result /= stoi(postfix_split[i]);
            if(element=="*")
                result *= stoi(postfix_split[i]);
        }
    }
    cout << "Ответ:" << result << endl;
}
int main()
{
    setlocale(LC_ALL, "RUS");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    cout << "Канбетов Р.Б. ДИПРБ-21. Лабораторная работа №5" << endl;
    int way = 1;
    while (way != 0) {
        cout << "выберите задание(чтобы выйти введите 0): ";
        cin >> way;
        if (way == 1) {
            int intervaltime;                   //интервал времени для моделирования
            cout << "введите интервал времени для моделирования(в минутах): ";
            cin >> intervaltime;
            cout << endl;
            Runway airport;
            for (int i = 0; airport.GetTime(intervaltime); ) {
                airport.AddPlane();
                airport.mainProcces();
                airport.changeQueueInUp();
                airport.Display();
                Sleep(5000);
            }
            cout << endl;
            cout << "общее кол-во обработанных запросов: " << countFly << endl;
            cout << "кол-во запросов на взлёт " << countReqPlaneinUp << endl;
            cout << "кол-во запросов на посадку " << countReqPlaneinDown << endl;
            cout << "кол-во принятых запросов на взлёт " << countAdoptedPlaneinUp << endl;
            cout << "кол-во принятых запросов на посадку " << countAdoptedPlaneinDown << endl;
            cout << "кол-во отклонённых запросов на взлёт " << countReqPlaneinUp - countAdoptedPlaneinUp << endl;
            cout << "кол-во отклонённых запросов на посадку " << countReqPlaneinDown - countAdoptedPlaneinDown << endl;
            cout << "кол-во взлетевших самолётов " << countPlaneFlyUp << endl;
            cout << "кол-во приземлившихся самолётов " << countPlaneFlyDown << endl;
            cout << "кол -во самолётов, оставшихся в очереди на взлёт " << countPlaneinQueueUp << endl;
            cout << "кол -во самолётов, оставшихся в очереди на посадку " << countPlaneinQueueDown << endl;
            cout << "среднее кол-во поступивших запросов на взлёт " << countReqPlaneinUp / (intervaltime / 15) << endl;
            cout << "среднее кол-во поступивших запросов на приземление " << countReqPlaneinDown / (intervaltime / 15) << endl;
        }
        if (way == 2) {
            BinaryTree<string> TreeSolution;
            TreeSolution.insert(50, "Опыт работы ?");
            TreeSolution.insert(20, "Тестовое задание пройдено ?");
            TreeSolution.insert(90, "Образование ?");
            TreeSolution.insert(0, "Собеседование.");
            TreeSolution.insert(30, "Отказ.");
            TreeSolution.insert(70, "Тестовое задание пройдено ?");
            TreeSolution.insert(100, "Отказ.");
            TreeSolution.insert(60, "Собеседование.");
            TreeSolution.insert(80, "Отказ.");
            EXS2(TreeSolution);
        }
        if (way == 3) {
            string postfix;
            cout << "Введите выражение:" << endl;
            cin >> postfix;
            EXS3(postfix);
        }
    }
    cout << "всего хорошего" << endl;
}