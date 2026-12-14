# SENG 225 — Tree Lab Package

## Contents / İçerik

- `Lecture_Notes/Tree_Lab_EN.md`: English student handout, three questions and expected outputs.
- `Lecture_Notes/Tree_Lab_TR.md`: Türkçe ders notu, aynı üç soru ve beklenen çıktılar.
- `Solutions/question1.c`: Binary tree construction and recursive traversals.
- `Solutions/question2.c`: BST insertion, duplicate handling and recursive search.
- `Solutions/question3.c`: Height, leaf count, balance checking and the O(n) bonus solution.

Each C file is standalone and has its own `main()` function. Compile separately. / Her C dosyası bağımsızdır ve kendi `main()` fonksiyonuna sahiptir. Ayrı ayrı derleyiniz.

## Compilation / Derleme

From the `Solutions` directory / `Solutions` klasöründe:

```bash
gcc -std=c11 -Wall -Wextra -pedantic question1.c -o question1
gcc -std=c11 -Wall -Wextra -pedantic question2.c -o question2
gcc -std=c11 -Wall -Wextra -pedantic question3.c -o question3
```

Run on Linux/macOS using `./question1`, `./question2`, `./question3`. On Windows with GCC/MinGW, use `-o question1.exe` (and likewise for the others), then run `.\question1.exe` in PowerShell.

## Instructor notes / Eğitmen notları

- Distribute the desired lecture note to students; keep the `Solutions` directory for instructor use if the questions are to be solved in class.
- Öğrencilere tercih edilen dildeki ders notunu dağıtabilirsiniz; sınıf içi çözüm için `Solutions` klasörünü ayrı tutunuz.
- Q1 review: The tree is not a BST because its left child (2) is greater than its root (1). / Ağaç BST değildir; sol çocuk (2), kökten (1) büyüktür.
- Q2 review: Sorted insertion produces a skewed BST; worst-case search is O(n). / Sıralı ekleme çarpık BST oluşturur; en kötü durumda arama O(n)'dir.
- Q3 review: Checking only the root is insufficient. An empty subtree has height -1, so -2 is reserved for imbalance in the optimized implementation. / Yalnızca kökü kontrol etmek yeterli değildir. Boş alt ağaç yüksekliği -1 olduğundan optimize çözümde dengesizlik için -2 kullanılır.

## Verification / Doğrulama

All three programs were compiled with GCC in C11 mode using `-Wall -Wextra -Werror -pedantic` and executed successfully. Their standard output exactly matches the expected output in the English lecture notes. The empty-tree checks and the assertions in Questions 2 and 3 passed.

Üç program da GCC ile C11 standardında, uyarılar hata kabul edilerek derlenmiş ve çalıştırılmıştır. Çıktılar İngilizce ders notundaki beklenen çıktılarla birebir eşleşmektedir. Boş ağaç kontrolleri ve ikinci/üçüncü sorulardaki assertion testleri başarıyla tamamlanmıştır.
