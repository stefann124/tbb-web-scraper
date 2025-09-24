# Paralelni web scraper (Intel TBB)

- **Predmet:** Paralelno programiranje
- **Godina:** 2024/25

Web scraper u C++-u koji preuzima i analizira katalog knjiga sa sajta [books.toscrape.com](https://books.toscrape.com), sajta napravljenog za vežbanje scrapinga. Stranice se preuzimaju paralelno (`parallel_for`, sa ponovnim pokušajima) i paralelno se parsiraju (gumbo) u thread-safe kontejnere. Statistike o knjigama (prosečna cena i ocena, broj knjiga sa 5 zvezdica, najskuplja knjiga) računaju se preko `parallel_reduce`, a knjige se sortiraju paralelnim quicksortom (`task_group`).
