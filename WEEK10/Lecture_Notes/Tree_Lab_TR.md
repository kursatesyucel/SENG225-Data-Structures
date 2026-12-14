# SENG 225 – Data Structures Lab: Trees

**Konu:** Binary Tree, Binary Search Tree (BST), Tree Traversal ve Recursive Tree Analysis  
**Programlama dili:** C  
**Önerilen süre:** 90 dakika  
**Ön bilgi:** `struct`, pointer, `malloc`, fonksiyonlar ve recursion

## Öğrenme kazanımları

- Ağaç veri yapısının temel kavramlarını açıklayabilmek.
- Pointer ve `struct` kullanarak bir binary tree oluşturabilmek.
- Preorder, inorder ve postorder dolaşma algoritmalarını uygulayabilmek.
- Binary Search Tree üzerinde ekleme ve arama işlemlerini gerçekleştirebilmek.
- Recursion kullanarak ağaç yüksekliğini, yaprak sayısını ve dengeli olup olmadığını hesaplayabilmek.

| Bölüm | Zorluk | Konu anlatımı | Uygulama |
|---|---|---:|---:|
| 1 | Kolay | 10 dk | 15 dk |
| 2 | Orta | 10 dk | 20 dk |
| 3 | Zor | 10 dk | 25 dk |
| **Toplam** | | **30 dk** | **60 dk** |

---

# Bölüm 1 – Binary Tree ve Tree Traversal

## 1.1. Ağaç (Tree) nedir?

Tree, verilerin hiyerarşik olarak tutulduğu doğrusal olmayan (non-linear) bir veri yapısıdır. Array ve linked list gibi doğrusal veri yapılarından farklı olarak bir düğüm birden fazla alt düğüme bağlanabilir.

```text
            10
           /  \
          5    20
         / \     \
        3   7     30
```

| Terim | Açıklama | Örnekte |
|---|---|---|
| Node | Ağacın bir veri elemanı | 10, 5, 20 ... |
| Root | Ağacın en üst düğümü | 10 |
| Edge | İki düğüm arasındaki bağlantı | 10 → 5 |
| Parent | Bir düğümün üst düğümü | 5, 3'ün parent'ıdır |
| Child | Bir düğümün doğrudan alt düğümü | 5 ve 20 |
| Leaf | Hiç çocuğu olmayan düğüm | 3, 7, 30 |
| Subtree | Bir düğüm ve onun tüm alt düğümleri | 5, 3, 7 |
| Depth | Root'tan düğüme kadar olan kenar sayısı | 7'nin depth'i 2 |
| Height | Düğümden en uzak yaprağa kadar olan kenar sayısı | Ağacın height'ı 2 |

Binary tree, her düğümün **en fazla iki çocuğa** sahip olduğu ağaç türüdür. Binary tree olması, değerlerin sıralı olduğu anlamına gelmez.

## 1.2. C dilinde bir ağaç düğümü

Linked list'teki `next` pointer'ı yerine iki pointer kullanılır: `left` ve `right`.

Aşağıdaki kod bütün sorular için ortak başlangıç kodudur:

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

Node *createNode(int data) {
    Node *newNode = malloc(sizeof *newNode);
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}
```

Örneğin üç düğümlü bir binary tree oluşturmak için:

```c
Node *root = createNode(10);
root->left = createNode(5);
root->right = createNode(20);
```

Bir çocuğun bulunmadığı durumda ilgili pointer `NULL` olur. `root == NULL` ise ağaç boştur.

## 1.3. Tree traversal (ağacı dolaşma)

Ağaçtaki tüm düğümleri belirli bir sırada ziyaret etme işlemine traversal denir. Depth-first traversal için üç temel yöntem vardır:

| Yöntem | Ziyaret sırası | Yukarıdaki 6 düğümlü örneğin çıktısı |
|---|---|---|
| Preorder | Root → Left → Right | `10 5 3 7 20 30` |
| Inorder | Left → Root → Right | `3 5 7 10 20 30` |
| Postorder | Left → Right → Root | `3 7 5 30 20 10` |

Recursion kullanırken her alt ağaç aynı kurala göre dolaşılır. Boş bir alt ağaçta fonksiyon durmalıdır.

Örnek: Sadece preorder traversal uygulaması.

```c
void preorder(Node *root) {
    if (root == NULL)
        return;

    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}
```

Inorder ve postorder için aynı üç işlemin sırası değiştirilir. Her traversal tüm düğümleri bir kez ziyaret eder: zaman karmaşıklığı `O(n)`, recursive çağrı yığını `O(h + 1)` (boş ağaçta sabit alan).

> Sınıf içi kısa soru: `printf` satırını iki recursive çağrı arasına koyarsak ziyaret sırası nasıl değişir?

## Soru 1 – Build and Traverse a Binary Tree (Kolay)

Aşağıda verilen binary tree'yi `createNode()` fonksiyonunu kullanarak manuel olarak oluşturunuz.

```text
              1
            /   \
           2     3
          / \     \
         4   5     6
```

### İstenenler

1. Ağacın altı düğümünü dinamik olarak oluşturunuz ve pointer bağlantılarını kurunuz.
2. Aşağıdaki üç traversal fonksiyonunu uygulayınız. Preorder için konu anlatımındaki kodu kullanabilirsiniz.
3. `main()` içerisinde fonksiyonları çağırarak her dolaşma sırasını ekrana yazdırınız.
4. Fonksiyonların boş ağaçta (`NULL`) hata vermediğini kontrol ediniz.

```c
void preorder(Node *root);
void inorder(Node *root);
void postorder(Node *root);
```

### Beklenen çıktı

```text
Preorder: 1 2 4 5 3 6
Inorder: 4 2 5 1 3 6
Postorder: 4 5 2 6 3 1
```

**Kısıt:** Traversal işlemleri recursion ile yapılmalıdır. Düğüm değerlerini doğrudan `printf` ile yazdırmak çözüm sayılmaz.

**Kontrol sorusu:** Bu ağaç bir Binary Search Tree midir? Neden?

---

# Bölüm 2 – Binary Search Tree (BST)

## 2.1. BST nedir?

Binary Search Tree, her düğüm için aşağıdaki sıralama kurallarını sağlayan özel bir binary tree'dir:

- Sol alt ağaçtaki tüm değerler düğümün değerinden küçüktür.
- Sağ alt ağaçtaki tüm değerler düğümün değerinden büyüktür.
- Her alt ağaç aynı kuralları sağlamalıdır.

Bu laboratuvarda tekrar eden değerler (duplicates) ağaca eklenmeyecektir.

```text
              40
            /    \
          20      60
         /  \    /  \
        10  30  50  70
```

BST üzerinde inorder traversal yapılırsa değerler küçükten büyüğe sıralanmış şekilde elde edilir. Ancak yalnızca doğrudan çocukların değerlerini kontrol etmek BST olduğunu kanıtlamaz; kural tüm alt ağaç için geçerlidir.

## 2.2. Insertion (ekleme)

Örnekteki BST'ye 25 eklemek için:

```text
25 < 40  → sola git
25 > 20  → sağa git
25 < 30  → sola git
NULL     → yeni düğümü oluştur
```

Recursive insertion algoritmasının sözde kodu:

```text
INSERT(root, value):
    Eğer root boşsa yeni düğümü döndür.
    Eğer value < root.data ise:
        root.left = INSERT(root.left, value)
    Eğer value > root.data ise:
        root.right = INSERT(root.right, value)
    root'u döndür.
```

Yeni düğümün adresi üst çağrıya döndürülerek ilgili pointer güncellenir. Bu nedenle boş ağaca ilk eleman eklenirken de dönüş değeri atanmalıdır:

```c
Node *root = NULL;
root = insert(root, 40);
root = insert(root, 20);
```

## 2.3. Search (arama)

BST'nin sıralama özelliği sayesinde aranan değer ile mevcut düğüm karşılaştırılarak yalnızca bir alt ağaca gidilir.

Örneğin 50 aranırken `40 → 60 → 50` yolu izlenir. Arama sırasında `NULL` ile karşılaşılırsa değer ağaçta bulunmamaktadır.

| İşlem | Dengeli BST | En kötü durum (çarpık BST) |
|---|---|---|
| Insertion | `O(log n)` | `O(n)` |
| Search | `O(log n)` | `O(n)` |
| Inorder traversal | `O(n)` | `O(n)` |

Standart BST kendiliğinden dengelenmez. Örneğin sıralı değerler eklenirse aşağıdaki gibi bir yapı oluşabilir:

```text
10
  \
   20
     \
      30
        \
         40
```

> Sınıf içi kısa soru: Bu ağaçta 40'ı bulmak için kaç düğüm ziyaret edilir? Binary search gibi her adımda eleman sayısı kesin olarak yarıya iner mi?

## Soru 2 – BST Insertion and Search (Orta)

Boş bir BST oluşturunuz ve aşağıdaki değerleri **verildikleri sırayla** ekleyiniz:

```c
int values[] = {50, 30, 70, 20, 40, 60, 80, 35, 40};
```

### İstenenler

1. `insert()` fonksiyonunu recursion kullanarak yazınız. Tekrar eden değerleri eklemeyiniz.
2. Bir döngü ile dizideki değerleri ağaca ekleyiniz. `root` başlangıçta `NULL` olmalıdır.
3. Soru 1'de yazdığınız `inorder()` fonksiyonunu kullanarak ağacın elemanlarını sıralı biçimde yazdırınız.
4. `search()` fonksiyonunu recursion kullanarak yazınız. Değer bulunursa `1`, bulunamazsa `0` döndürmelidir.
5. Sırasıyla `35`, `80` ve `65` değerlerini arayınız. Sonuçları ekrana yazdırınız.

```c
Node *insert(Node *root, int data);
int search(Node *root, int target);
```

### Beklenen çıktı

```text
Inorder: 20 30 35 40 50 60 70 80
Search 35: Found
Search 80: Found
Search 65: Not found
```

**Ek test:** Boş bir ağaçta `search(NULL, 50)` çağrısı `0` döndürmelidir.

**Kontrol sorusu:** Verilen elemanlar küçükten büyüğe sıralanarak eklenmiş olsaydı arama işleminin en kötü durum karmaşıklığı ne olurdu?

---

# Bölüm 3 – Recursive Tree Analysis

## 3.1. Height ve leaf count

Bir ağacın yüksekliği (height), root'tan en uzak yaprağa kadar olan yolun kenar sayısıdır. Bu laboratuvarda aşağıdaki tanımlar kullanılacaktır:

```text
Boş ağaç:          height = -1
Tek düğümlü ağaç:  height = 0
```

Örnek:

```text
             8               height = 2 (8 için)
           /   \
          4     12           height = 1 (4 için)
         / \
        2   6                height = 0 (2, 6 ve 12 için)
```

Bir düğümün yüksekliği, iki alt ağacın yüksekliğinden büyük olanına 1 eklenerek hesaplanır:

```text
height(node) = 1 + max(height(node.left), height(node.right))
height(NULL) = -1
```

Yaprak düğüm (leaf), hem `left` hem de `right` pointer'ı `NULL` olan düğümdür. Örnek ağaçta 2, 6 ve 12 olmak üzere üç yaprak vardır.

Recursion ile bir ağacın özelliklerini hesaplarken üç durumu düşünmek yararlıdır:

1. Boş ağaç: Base case nedir?
2. Tek düğüm / yaprak: Bu düğümün katkısı nedir?
3. Alt ağaçlar: Sol ve sağ alt ağaçların sonuçları nasıl birleştirilir?

Örnek olarak toplam düğüm sayısını hesaplayan fonksiyon:

```c
int countNodes(Node *root) {
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}
```

## 3.2. Height-balanced tree

Bir binary tree, **her düğümde** sol ve sağ alt ağaçların yükseklik farkı en fazla 1 ise height-balanced olarak adlandırılır.

```text
abs(height(left) - height(right)) <= 1
```

```text
        Balanced                 Not balanced

           20                          20
          /  \                        /
        10    30                     10
        /                           /
       5                           5
```

İlk ağaçta tüm düğümler koşulu sağlar. İkinci ağaçta 20'nin sol alt ağacının yüksekliği 1, sağ alt ağacının yüksekliği -1'dir. Fark 2 olduğu için ağaç dengeli değildir.

Yalnızca root'u kontrol etmek yeterli değildir. Root dengeli görünse bile alt ağaçlardan biri dengesiz olabilir. Boş ağaç dengeli kabul edilir.

> Sınıf içi kısa soru: Bir düğümün yalnızca bir yaprak çocuğu varsa o düğüm dengeli midir? (Yükseklik farkını düşününüz.)

## Soru 3 – Analyze a Binary Search Tree (Zor)

Soru 2'deki `insert()` fonksiyonunu kullanarak iki ayrı BST oluşturunuz:

```c
int valuesA[] = {50, 30, 70, 20, 40, 60, 80, 35};
int valuesB[] = {50, 30, 70, 20, 40, 80, 10, 90};
```

### İstenenler

Aşağıdaki fonksiyonları recursion kullanarak yazınız:

```c
int height(Node *root);
int countLeaves(Node *root);
int isBalanced(Node *root);
```

1. `height()` ağacın yüksekliğini kenar sayısı cinsinden hesaplamalıdır. Boş ağaç için `-1` döndürmelidir.
2. `countLeaves()` çocuğu olmayan düğümlerin toplam sayısını döndürmelidir. Boş ağaç için `0` döndürmelidir.
3. `isBalanced()` ağacın tamamının height-balanced olup olmadığını kontrol etmelidir. Dengeli ise `1`, değilse `0` döndürmelidir.
4. İki ağacı ayrı ayrı analiz ederek sonuçları aşağıdaki formatta yazdırınız. Soru 1'deki traversal fonksiyonlarını kullanmanız serbesttir.

### Beklenen çıktı

```text
Tree A:
Height: 3
Leaf count: 4
Balanced: Yes

Tree B:
Height: 3
Leaf count: 3
Balanced: No
```

**Dikkat:** Tree B'nin root'undaki yükseklik farkı 0'dır; buna rağmen 70 düğümündeki fark 2 olduğu için ağaç dengeli değildir. Bu test, yalnızca root'u kontrol eden hatalı çözümleri yakalar.

### Ek testler

| Girdi | Height | Leaf count | Balanced |
|---|---:|---:|---|
| Boş ağaç | -1 | 0 | Yes |
| `{10}` | 0 | 1 | Yes |
| `{10, 20}` | 1 | 1 | Yes |
| `{10, 20, 30, 40}` | 3 | 1 | No |

### Bonus – Tek dolaşımda denge kontrolü

`isBalanced()` fonksiyonu her düğümde `height()` çağırırsa bazı alt ağaçlar tekrar tekrar dolaşılabilir. Bu yaklaşımın en kötü durum üst sınırı `O(n²)`'dir.

Denge kontrolünü tek bir postorder dolaşımında, `O(n)` zaman karmaşıklığı ile yapacak bir yardımcı fonksiyon tasarlayınız. Normal yükseklik ile dengesizliği birbirinden ayırt etmek için örneğin `-2` özel dönüş değeri olarak kullanılabilir.

---

## Genel kodlama kuralları

- Tüm temel ağaç işlemleri pointer ve recursion kullanılarak gerçekleştirilmelidir.
- `NULL` durumları güvenli biçimde ele alınmalıdır.
- Her soruda verilen fonksiyon imzaları korunmalıdır.
- `malloc` ile ayrılan düğümlerin program sonunda `free()` ile serbest bırakılması önerilir. Önce çocuklar, ardından ilgili düğüm serbest bırakılmalıdır (postorder).
- Sorular ayrı `.c` dosyaları olarak teslim edilebilir: `question1.c`, `question2.c`, `question3.c`. Ortak fonksiyonlar sonraki sorularda yeniden kullanılabilir.

Örnek derleme komutu:

```bash
gcc -std=c11 -Wall -Wextra -pedantic question1.c -o question1
```

## Lab sonunda hatırlanması gerekenler

| Kavram | Ana fikir |
|---|---|
| Binary Tree | Bir düğüm en fazla iki çocuğa sahiptir. |
| BST | Sol alt ağaç küçük, sağ alt ağaç büyük değerler içerir. |
| Preorder | Root, Left, Right |
| Inorder | Left, Root, Right; BST için sıralı çıktı. |
| Postorder | Left, Right, Root; alt ağaç sonuçlarını birleştirmek için uygundur. |
| Recursion | Base case ve daha küçük alt problemlere ayrıştırma. |
| Height | En uzun root–leaf yolunun kenar sayısı. |
| Balance | Her düğümde alt ağaç yükseklikleri arasındaki fark en fazla 1. |
