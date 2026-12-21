# C tilida kichik HTTP server: boshlovchilar uchun qo‘llanma

Ushbu qo‘llanma repository ichidagi kichik Linux serverini tushuntiradi. Maqsad professional web-server yaratish emas. Maqsad — odatda framework ortida yashirin qoladigan jarayonlarni ko‘rish: socket yaratish, TCP ulanishini qabul qilish, HTTP baytlarini o‘qish va javob yuborish.

## 1. Katta manzara: client, TCP va HTTP

Brauzer, `curl` yoki mobil ilova — HTTP **client**. U **server**ga so‘rov yuboradi, server esa javob qaytaradi.

- **HTTP** so‘rov va javob qanday tuzilishini belgilaydi: method, path, header, status kodi va body.
- **TCP** ikki tomon orasida ishonchli va tartibli baytlar oqimini yetkazadi.
- **Socket** — dastur tarmoq orqali aloqa qilish uchun operatsion tizim taqdim etadigan interfeys.

Oddiy o‘xshatish: HTTP — suhbatning tili; TCP — xabarni yetkazib beradigan xizmat; socket esa dastur shu xizmatdan foydalanadigan aloqa nuqtasi.

## 2. Serverning ishlash ketma-ketligi

```text
socket() -> setsockopt() -> bind() -> listen() -> accept()
                                              |
                             recv() CRLF CRLF gacha
                                              |
                                          send()
                                              |
                                           close()
```

### `socket()` — Linux’dan tarmoq endpointi so‘rash

```c
socket(AF_INET, SOCK_STREAM, 0);
```

- `AF_INET` IPv4 manzillarini tanlaydi.
- `SOCK_STREAM` baytlar oqimini so‘raydi; ushbu address family va socket type uchun `0` protokolni Linux standart TCP sifatida tanlashiga imkon beradi.
- Funksiya qaytargan son — **file descriptor**. U shu jarayon ichidagi ochiq socketni aniqlaydi. Bu port raqami emas.

### `setsockopt()` — serverni qayta ishga tushirishni yengillashtirish

Dastur `SO_REUSEADDR` parametrini yoqadi. Bu ayrim holatlarda yaqinda ishlatilgan lokal manzilni qayta bog‘lashga yordam beradi. Biroq boshqa faol server egallab turgan portni tortib olish imkonini bermaydi.

### `bind()` — lokal IP va portni belgilash

Server odatda `127.0.0.1` va `8080` portiga ulanadi.

- `127.0.0.1` — IPv4 loopback manzili, ya’ni kompyuterning o‘ziga murojaat.
- `8080` — lokal xizmatning port raqami.
- `htons()` 16 bitli port qiymatini, `htonl()` esa 32 bitli manzil qiymatini tarmoq baytlar tartibiga o‘tkazadi.

Server faqat loopback manziliga bog‘langani uchun Wi-Fi tarmog‘idagi boshqa telefon yoki kompyuter unga shu manzil orqali kira olmaydi. Bu mashqni lokal saqlash uchun ataylab qilingan.

### `listen()` — ulanishlarni kutish holati

`listen()` yadroga ushbu socket uchun kiruvchi ulanish urinishlarini navbatga qo‘yishni bildiradi. Uning `backlog` parametri — navbat uchun so‘rov; bu dastur faqat shuncha mijozga xizmat qila oladi degani emas.

### `accept()` — client ulanishini qabul qilish

`accept()` ulanish kelguncha kutadi. U muvaffaqiyatli tugaganda yangi **connected socket descriptor** qaytaradi.

Ikki descriptorning vazifasi farq qiladi:

- listening socket yangi ulanishlarni kutadi;
- qabul qilingan socket ulangan client bilan ma’lumot almashadi.

Bu loyiha `accept()`ni faqat bir marta chaqiradi va keyin listening socketni yopadi. Shu sababli dastur bitta clientga javob berib, tugaydi. Bitta client cheklovi faqat `listen(..., 1)` sababli emas, dasturning ishlash ketma-ketligi sababli yuzaga keladi.

## 3. HTTP so‘rovini o‘qish

`curl` yuboradigan oddiy so‘rov taxminan shunday ko‘rinadi:

```http
GET / HTTP/1.1\r\n
Host: 127.0.0.1:8080\r\n
User-Agent: curl\r\n
\r\n
```

Oxiridagi bo‘sh qator muhim. HTTP headerlari bilan body o‘rtasidagi chegara to‘rtta bayt orqali belgilanadi: `\r\n\r\n` (CR LF CR LF).

Server quyidagi chaqiruvdan foydalanadi:

```c
recv(client_fd, buffer + used, 1, 0);
```

Bu yerda ataylab har safar bittadan bayt o‘qiladi. Shunda boshlovchi header tugashini aniqlash jarayonini ko‘ra oladi. Lekin bu sekin usul: har bir bayt uchun alohida system call bajariladi. Haqiqiy server odatda kattaroq bo‘laklarni o‘qiydi va TCP oqimida chegara qayerga to‘g‘ri kelishidan qat’i nazar ishlaydigan parserga ega bo‘ladi.

### TCP HTTP xabari chegaralarini saqlamaydi

TCP — baytlar oqimi. Bitta `recv()` chaqiruvi bitta to‘liq HTTP so‘rovini qaytarishi kafolatlanmagan. So‘rov bir nechta bo‘lakda kelishi yoki bir necha bo‘lak ma’lumot bir vaqtda o‘qishga tayyor bo‘lishi mumkin. Xabar chegarasini aniqlash ilovaning vazifasi.

`\r\n\r\n` ketma-ketligi faqat **headerlar tugaganini** bildiradi, butun so‘rov tugaganini emas. Masalan, `POST` so‘rovida headerlardan keyin body ham kelishi mumkin. Ushbu namuna body'ni o‘qimaydi va tahlil qilmaydi.

## 4. HTTP javobini yuborish

Server quyidagiga o‘xshash javob tayyorlaydi:

```http
HTTP/1.1 200 OK\r\n
Content-Type: text/plain; charset=utf-8\r\n
Content-Length: 6\r\n
Connection: close\r\n
\r\n
hello
```

- `HTTP/1.1 200 OK` — status qatori. `200` so‘rov muvaffaqiyatli bajarilganini bildiradi.
- `Content-Type` — body oddiy UTF-8 matn ekanini bildiradi.
- `Content-Length: 6` — faqat body uzunligini baytlarda bildiradi: `h`, `e`, `l`, `l`, `o` va yangi qator (`\n`).
- `Connection: close` — javobdan keyin ulanish yopilishini bildiradi.
- Bo‘sh qator headerlarni tugatadi; undan keyin body keladi.

C tilida string literal oxiriga avtomatik `\0` belgisi qo‘shiladi. U C dasturi uchun kerak, lekin HTTP body tarkibiga kirmaydi. Shu sabab kod `sizeof RESPONSE_BODY - 1` ishlatib, shu belgini hisobdan chiqaradi.

### Nega `send()` sikl ichida?

`send()` so‘ralgan barcha baytlarni bir martada qabul qilishi shart emas. Dastur yuborilgan baytlar sonini hisoblab boradi va qolgan qismni keyingi chaqiruvda yuboradi. Bu **partial write** bilan ishlash deyiladi.

`send()`ga beriladigan uzunlik butun HTTP javobini qamrab oladi: status qatori + headerlar + ajratuvchi bo‘sh qator + body. `Content-Length` esa faqat body uzunligini hisoblaydi. Bu ikki qiymat bir xil emas.

## 5. Kompilyatsiya va ishga tushirish

Kerak bo‘ladi: Linux yoki WSL, GCC/Clang, GNU Make va `curl`.

```bash
make
./build/http-server
```

Ikkinchi terminalda:

```bash
curl --noproxy '*' --http1.1 -i http://127.0.0.1:8080/
```

Dastur bitta clientga xizmat ko‘rsatib, tugaydi. Yana so‘rov yuborishdan oldin uni qayta ishga tushiring. Boshqa portni tanlash mumkin:

```bash
./build/http-server 18080
curl --noproxy '*' --http1.1 -i http://127.0.0.1:18080/
```

Avtomatik tekshiruv:

```bash
make test
```

## 6. Ushbu namuna nimalarni bajarmaydi?

Bu o‘quv namunasi, to‘liq HTTP server emas. U:

- HTTP method, request path, HTTP versiyasi, `Host` yoki boshqa headerlarni tekshirmaydi;
- so‘rov body qismini o‘qimaydi va qayta ishlamaydi;
- bir nechta clientga yoki bitta ulanishdagi bir nechta so‘rovga xizmat qilmaydi;
- routing, statik fayllar, timeout, TLS/HTTPS yoki autentifikatsiyani amalga oshirmaydi;
- HTTP/1.1 standartining to‘liq parsing qoidalarini bajarmaydi.

Server faqat loopback manzilida ishlaydi va lokal muhitda qolishi kerak. Uni ishonchsiz tarmoqqa chiqarmang va haqiqiy foydalanuvchilar yoki maxfiy ma’lumotlar uchun ishlatmang.

## 7. Mustaqil mashqlar

1. `RESPONSE_BODY` qiymatini `"Salom, dunyo!\n"` ga o‘zgartiring. Qayta kompilyatsiya qiling va `Content-Length` avtomatik o‘zgarganini ko‘ring.
2. Buyruq satri argumenti orqali boshqa portda serverni ishga tushiring.
3. Serverni ishga tushirib, so‘rov va javobni ko‘rish uchun `curl -v` dan foydalaning.
4. Linux’da `strace -e trace=network ./build/http-server` orqali socket system call'larini kuzating.
5. Keyingi loyiha sifatida request line'ni tahlil qilishni, keyin bir nechta path'ni qo‘llashni qo‘shing. Parallel ulanishlardan oldin timeout va body'ni xavfsiz o‘qishni amalga oshiring.

## Qo‘shimcha manbalar

- Trish, [Build an HTTP Server in C on Linux With curl](https://devlogz.com/topics/networking/http-server-c/), Devlogz. Ushbu repository maqolani ko‘chirmaydi; undagi g‘oyalar asosida mustaqil o‘quv izoh va implementatsiya beradi.
- [RFC 9112 — HTTP/1.1](https://www.rfc-editor.org/rfc/rfc9112)
- Linux man-pages: [`socket(2)`](https://man7.org/linux/man-pages/man2/socket.2.html), [`bind(2)`](https://man7.org/linux/man-pages/man2/bind.2.html), [`listen(2)`](https://man7.org/linux/man-pages/man2/listen.2.html), [`accept(2)`](https://man7.org/linux/man-pages/man2/accept.2.html), [`recv(2)`](https://man7.org/linux/man-pages/man2/recv.2.html), [`send(2)`](https://man7.org/linux/man-pages/man2/send.2.html).
