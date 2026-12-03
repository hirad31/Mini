# Mini Language 5.0.0

[English](#english) | [فارسی](#فارسی)

## Contents / فهرست

**English**
- [What's New in 5.0.0](#whats-new-in-500)
- [Features](#features)
- [Developer Mode & C++ Plugins](#developer-mode--c-plugins)
- [Standalone Executables](#standalone-executables)
- [Build Requirements](#build-requirements)
- [Running Mini](#running-mini)
- [Platform Notes](#platform-notes)
- [Project Philosophy](#project-philosophy)
- [Development Status](#development-status)
- [Contributing](#contributing)
- [Creators & Credits](#creators--credits)
- [License](#license)

**فارسی**
- [ویژگی‌های جدید نسخه 5.0.0](#ویژگیهای-جدید-نسخه-500)
- [ویژگی‌ها](#ویژگیها)
- [Developer Mode و پلاگین‌های C++](#developer-mode-و-پلاگینهای-c)
- [ساخت فایل اجرایی مستقل](#ساخت-فایل-اجرایی-مستقل)
- [پیش‌نیازهای ساخت](#پیشنیازهای-ساخت)
- [اجرای Mini](#اجرای-mini)
- [نکات مربوط به سیستم‌عامل‌ها](#نکات-مربوط-به-سیستمعاملها)
- [فلسفه Mini](#فلسفه-mini)
- [وضعیت توسعه](#وضعیت-توسعه)
- [مشارکت در توسعه](#مشارکت-در-توسعه)
- [سازندگان و قدردانی](#سازندگان-و-قدردانی)
- [مجوز](#مجوز)

**A simple language. Powerful possibilities.**

---

## English

**Mini** is a lightweight, beginner-friendly, interpreted programming language written in C++.

Mini is designed to make programming easier to learn while offering powerful features for creating scripts, utilities, automation tools, and small applications.

Mini focuses on:

- Readability
- Simplicity
- Beginner-friendly syntax
- Extensibility
- Cross-platform development

**🇮🇷 Made by an Iranian developer.**

---

## What's New in 5.0.0

Mini 5.0.0 introduces several improvements and new features:

- Improved nested `if`, `while`, `for`, and `repeat` blocks.
- Support for both keyword-based and brace-delimited control-flow blocks.
- Improved nested function and control-flow handling.
- Fixed `stop` behavior inside active loops.
- Improved keyboard waiting and input handling.
- Added POSIX keyboard polling support.
- Improved command parsing and quoted arguments.
- Fixed inline color handling in `println`.
- Added a restricted Developer Mode.
- Added native C++ plugin support.
- Added `devc` and `devp` plugin compilation commands.
- Added `.miniplugin` native plugin binaries.
- Added `.minih` plugin header support.
- Added a plugin API (ABI v1).
- Improved built-in help and documentation.
- Added Linux, macOS, and Windows build workflows.

---

## Features

### 1. Variables

```mini
name = "Mini"
age = 5

println name
println age
```

### 2. Input

```mini
name = input "Enter your name: "
println "Hello" name
```

### 3. Conditions

```mini
x = 10

if x > 5
    println "Big"
elif x == 5
    println "Equal"
else
    println "Small"
endif
```

### 4. Loops

**While Loop**

```mini
x = 0

while x < 5
    println x
    inc x
endwhile
```

**Repeat Loop**

```mini
repeat 3 times
    println "Hello!"
endrepeat
```

Mini supports nested control-flow blocks.

### 5. Functions

```mini
func hello(name)
    println "Hello" name
endfunc

call hello("Mini")
```

Functions can return values:

```mini
func add(a,b)
    return a+b
endfunc

println call add(5,7)
```

### 6. Arrays

```mini
numbers = [10,20,30]

println numbers[0]
println numbers[1]
println numbers[2]
```

### 7. Math Operations

```mini
println 2+3*4
println (2+3)*4
println 2^8
println 25^0.5
```

### 8. File Operations

```mini
file_write "save.txt" "Hello"

println file_read "save.txt"
```

Mini also provides additional file and string utilities.

### 9. Error Handling

Mini supports `try` and `catch` for handling runtime errors.

### 10. Modern Language Features

Mini includes features such as:

- Classes and inheritance
- Arrow functions
- Dictionaries and objects
- F-strings
- Multi-line strings
- Optional chaining
- Null coalescing
- Spread operator
- Range operator
- Switch/case
- Collection functions such as `map`, `filter`, `reduce`, and `find`

### 11. Console Colors

Mini supports inline terminal colors.

```mini
print "{:red:}Hello{:end:}"

print {:light_green:}Welcome to Mini!{:end:}
```

Available color styles include normal, dark, light, bright, bold, dim, and underline.

Use `--nocolor` to disable ANSI color output.

### 12. Keyboard and Mouse Input

Mini supports keyboard waiting and input polling.

```mini
wait key enter
```

Keyboard polling example:

```mini
while true
    key_pressed "a"

    if key_pressed
        println "A is pressed!"
    endif

    sleep 10
endwhile
```

Mouse input and position polling are also available.

---

## Developer Mode & C++ Plugins

One of the important features introduced in Mini 5.0.0 is its native C++ plugin system.

Mini allows developers to extend the language using native C++ code.

### Enter Developer Mode

Start Mini and type:

```text
dev
```

Developer Mode provides a restricted environment for plugin development.

### Compile a Plugin

```text
devc :;: plugin_name :;:
```

Compile a plugin from an explicit source path:

```text
devp :;: plugin.mini :;:
```

You can also compile a plugin directly from the command line:

```bash
mini devp plugin.mini
```

### Plugin Files

Mini 5.0.0 supports:

- `.mini` — plugin source containers
- `.miniplugin` — compiled native plugins
- `.minih` — plugin header containers

### Load a Plugin

Inside a regular Mini program:

```mini
add :;: plugin_name :;:
```

Mini provides Plugin API v1 for registering commands, printing text, reading and modifying variables, and reporting errors.

**Security note:** Native plugins run with the permissions of the Mini process. Only load plugins from trusted developers.

---

## Standalone Executables

Mini can package a Mini source file together with an embedded interpreter.

Example:

```bash
mini --compile game.mini game.exe
```

This creates a standalone executable containing the interpreter and the selected Mini source.

The generated program extracts its embedded files into a temporary directory, executes the program, and cleans up the temporary files afterward.

---

## Quick Start

### Linux

```bash
chmod +x build.sh
./build.sh
./build/mini --version
./build/mini program.mini
```

### Windows

```bat
build.bat
build\mini.exe --version
build\mini.exe program.mini
```

For compiler requirements and cross-compilation instructions, see [Build Requirements](#build-requirements).

---

## Build Requirements

Building Mini from source requires:

- A C++17-compatible compiler
- CMake (optional, for CMake builds)

Prebuilt Mini executables do not require a separate C++ compiler.

### Linux (Ubuntu / Linux Mint / Debian)

Install the compiler:

```bash
sudo apt update
sudo apt install g++
```

Build Mini:

```bash
chmod +x build.sh
./build.sh
```

Run:

```bash
./build/mini --version
```

### Windows

Use a recent MinGW-w64 toolchain with C++17 support.

Run:

```bat
build.bat
```

The executable will be created at:

```text
build\mini.exe
```

Run:

```bat
build\mini.exe --version
```

### Build Windows EXE from Linux

You can also cross-compile Mini for Windows without using a Windows computer.

On Ubuntu or Linux Mint:

```bash
sudo apt update
sudo apt install g++-mingw-w64-x86-64
```

Then:

```bash
chmod +x build_windows.sh
./build_windows.sh
```

The Windows executable will be generated in:

```text
build/windows/mini.exe
```

This method uses MinGW-w64 on Linux.

### macOS

Install Apple's command-line developer tools:

```bash
xcode-select --install
```

Then:

```bash
chmod +x build.sh
./build.sh
```

### CMake

Mini also supports CMake:

```bash
cmake -S . -B build-cmake
cmake --build build-cmake --config Release
```

---

## Running Mini

Run a Mini program:

```bash
mini program.mini
```

Start the interactive console:

```bash
mini
```

Show help:

```bash
mini --help
```

Show version:

```bash
mini --version
```

Disable colors:

```bash
mini --nocolor program.mini
```

---

## Platform Notes

Mini supports platform-specific implementations for Windows, Linux, and macOS.

Some features, especially terminal input, keyboard handling, native plugins, and shared libraries, may behave differently depending on the operating system.

For the best terminal experience, use a modern terminal emulator with ANSI support.

---

## Project Philosophy

Mini is not designed to replace C++, Python, Java, or other established programming languages.

Its goal is to provide a simple and enjoyable programming experience while remaining powerful enough for useful projects.

Mini aims to be:

- Easy to learn
- Easy to read
- Lightweight
- Extensible
- Beginner-friendly
- Suitable for small and medium-sized projects

---

## Development Status

Mini is actively being developed.

Although version 5.0.0 includes many features and improvements, bugs may still exist.

Bug reports, suggestions, and contributions are welcome!

When reporting a problem, include:

- Your operating system
- Mini version
- A small example that reproduces the problem
- The complete error message, if available

---

## Contributing

Contributions are welcome!

You can help Mini by:

- Reporting bugs
- Improving documentation
- Creating examples
- Developing native plugins
- Suggesting new features
- Improving cross-platform compatibility

Please open an issue before making large or incompatible changes.

---

## Creators & Credits

- **Project creator:** [hirad31](https://github.com/hirad31)
- **AI development assistance:** [ChatGPT](https://chatgpt.com/) by OpenAI and [DeepSeek](https://www.deepseek.com/)

ChatGPT and DeepSeek are acknowledged as AI tools that assisted during development. The project creator and maintainer is **hirad31**. These acknowledgements do not describe the AI tools as project owners or human maintainers.

## License

Mini is distributed under the **MIT License**.

See the `LICENSE` file for details.

---

Made with ❤️ in C++ by [hirad31](https://github.com/hirad31) 🇮🇷

---

# فارسی

**Mini** یک زبان برنامه‌نویسی تفسیری سبک و مناسب برای مبتدیان است که با C++ نوشته شده است.

هدف Mini آسان‌تر کردن یادگیری برنامه‌نویسی است؛ درحالی‌که امکانات کافی برای ساخت اسکریپت‌ها، ابزارهای کاربردی، برنامه‌های خودکارسازی و برنامه‌های کوچک را فراهم می‌کند.

Mini روی موارد زیر تمرکز دارد:

- خوانایی
- سادگی
- دستورات قابل فهم برای مبتدیان
- قابلیت توسعه
- برنامه‌نویسی چندسکویی

**🇮🇷 ساخته‌شده توسط یک توسعه‌دهنده ایرانی.**

---

## ویژگی‌های جدید نسخه 5.0.0

در نسخه 5.0.0 قابلیت‌ها و بهبودهای زیادی اضافه شده‌اند:

- بهبود حلقه‌ها و شرط‌های تو‌در‌تو شامل `if`، `while`، `for` و `repeat`.
- پشتیبانی از بلوک‌های دستوری با پایان‌دهنده و بلوک‌های آکولادی.
- بهبود مدیریت توابع و ساختارهای تو‌در‌تو.
- اصلاح عملکرد دستور `stop` در حلقه‌های فعال.
- بهبود انتظار برای ورودی صفحه‌کلید.
- اضافه شدن پشتیبانی از بررسی ورودی صفحه‌کلید در Linux و سیستم‌های POSIX.
- بهبود تجزیه دستورات و متن‌های نقل‌قول‌شده.
- اصلاح نمایش و بازنشانی رنگ‌ها در `println`.
- اضافه شدن Developer Mode.
- اضافه شدن سیستم پلاگین‌های native با C++.
- اضافه شدن دستورات `devc` و `devp`.
- اضافه شدن فایل‌های باینری پلاگین با پسوند `.miniplugin`.
- پشتیبانی از فایل‌های هدر `.minih`.
- اضافه شدن Plugin API نسخه ۱.
- بهبود راهنماها و مستندات داخلی.
- اضافه شدن روش‌های ساخت برای Linux، macOS و Windows.

---

## ویژگی‌ها

### ۱. متغیرها

```mini
name = "Mini"
age = 5

println name
println age
```

### ۲. ورودی

```mini
name = input "Enter your name: "
println "Hello" name
```

### ۳. شرط‌ها

```mini
x = 10

if x > 5
    println "Big"
elif x == 5
    println "Equal"
else
    println "Small"
endif
```

### ۴. حلقه‌ها

**حلقه While**

```mini
x = 0

while x < 5
    println x
    inc x
endwhile
```

**حلقه Repeat**

```mini
repeat 3 times
    println "Hello!"
endrepeat
```

Mini از ساختارهای تو‌در‌تو نیز پشتیبانی می‌کند.

### ۵. توابع

```mini
func hello(name)
    println "Hello" name
endfunc

call hello("Mini")
```

توابع قابلیت بازگرداندن مقدار نیز دارند:

```mini
func add(a,b)
    return a+b
endfunc

println call add(5,7)
```

### ۶. آرایه‌ها

```mini
numbers = [10,20,30]

println numbers[0]
println numbers[1]
println numbers[2]
```

### ۷. عملیات ریاضی

```mini
println 2+3*4
println (2+3)*4
println 2^8
println 25^0.5
```

### ۸. عملیات فایل

```mini
file_write "save.txt" "Hello"

println file_read "save.txt"
```

Mini همچنین ابزارهای دیگری برای کار با فایل‌ها و رشته‌ها دارد.

### ۹. مدیریت خطا

Mini از دستورات `try` و `catch` برای مدیریت خطاهای زمان اجرا پشتیبانی می‌کند.

### ۱۰. قابلیت‌های مدرن زبان

از جمله قابلیت‌های Mini:

- کلاس‌ها و وراثت
- توابع Arrow
- دیکشنری‌ها و آبجکت‌ها
- F-Strings
- رشته‌های چندخطی
- Optional Chaining
- Null Coalescing
- Spread Operator
- Range Operator
- Switch/Case
- توابع مجموعه‌ای مانند `map`، `filter`، `reduce` و `find`

### ۱۱. رنگ‌های ترمینال

Mini از رنگ‌های درون‌خطی پشتیبانی می‌کند.

```mini
print "{:red:}Hello{:end:}"

print {:light_green:}Welcome to Mini!{:end:}
```

رنگ‌های مختلفی مانند معمولی، تیره، روشن، پررنگ، کم‌رنگ و زیرخط‌دار پشتیبانی می‌شوند.

برای غیرفعال کردن رنگ‌ها از `--nocolor` استفاده کنید.

### ۱۲. ورودی صفحه‌کلید و ماوس

Mini از انتظار برای فشرده شدن کلید و بررسی ورودی‌ها پشتیبانی می‌کند.

```mini
wait key enter
```

مثال بررسی صفحه‌کلید:

```mini
while true
    key_pressed "a"

    if key_pressed
        println "A is pressed!"
    endif

    sleep 10
endwhile
```

بررسی ورودی ماوس و موقعیت آن نیز پشتیبانی می‌شود.

---

## Developer Mode و پلاگین‌های C++

یکی از قابلیت‌های مهم نسخه 5.0.0، سیستم پلاگین native با استفاده از C++ است.

توسعه‌دهندگان می‌توانند با نوشتن کد C++ قابلیت‌ها و دستورات جدیدی به Mini اضافه کنند.

### ورود به Developer Mode

ابتدا Mini را اجرا کرده و دستور زیر را وارد کنید:

```text
dev
```

Developer Mode محیطی محدودشده برای توسعه و ساخت پلاگین فراهم می‌کند.

### ساخت پلاگین

```text
devc :;: plugin_name :;:
```

ساخت پلاگین با مسیر مشخص:

```text
devp :;: plugin.mini :;:
```

همچنین می‌توانید مستقیماً از خط فرمان پلاگین بسازید:

```bash
mini devp plugin.mini
```

### فایل‌های پلاگین

Mini 5.0.0 از این فایل‌ها پشتیبانی می‌کند:

- `.mini` — فایل منبع پلاگین
- `.miniplugin` — پلاگین native کامپایل‌شده
- `.minih` — فایل هدر پلاگین

### بارگذاری پلاگین

در یک برنامه عادی Mini:

```mini
add :;: plugin_name :;:
```

Mini دارای Plugin API نسخه ۱ است که امکان ثبت دستور، چاپ متن، خواندن و تغییر متغیرها و گزارش خطا را فراهم می‌کند.

**نکته امنیتی:** پلاگین‌های native با مجوزهای خود برنامه Mini اجرا می‌شوند. فقط پلاگین‌هایی را بارگذاری کنید که به توسعه‌دهنده آن‌ها اعتماد دارید.

---

## ساخت فایل اجرایی مستقل

Mini می‌تواند یک فایل Mini را به همراه نسخه‌ای از مفسر در یک فایل اجرایی مستقل بسته‌بندی کند.

مثال:

```bash
mini --compile game.mini game.exe
```

فایل خروجی شامل مفسر و سورس برنامه Mini خواهد بود.

برنامه فایل‌های داخلی خود را در یک پوشه موقت استخراج می‌کند، اجرا می‌کند و سپس فایل‌های موقت را پاک می‌کند.

---

## شروع سریع

### لینوکس

```bash
chmod +x build.sh
./build.sh
./build/mini --version
./build/mini program.mini
```

### ویندوز

```bat
build.bat
build\mini.exe --version
build\mini.exe program.mini
```

برای مشاهده پیش‌نیازهای کامپایل و راهنمای ساخت نسخه ویندوز از لینوکس، بخش [پیش‌نیازهای ساخت](#پیشنیازهای-ساخت) را ببینید.

---

## پیش‌نیازهای ساخت

برای کامپایل Mini از سورس کد به موارد زیر نیاز دارید:

- کامپایلر سازگار با C++17
- CMake (اختیاری، برای ساخت با CMake)

برای اجرای فایل‌های اجرایی از پیش ساخته‌شده، نیازی به نصب کامپایلر C++ ندارید.

### لینوکس (Ubuntu / Linux Mint / Debian)

نصب کامپایلر:

```bash
sudo apt update
sudo apt install g++
```

ساخت Mini:

```bash
chmod +x build.sh
./build.sh
```

اجرا:

```bash
./build/mini --version
```

### ویندوز

از یک نسخه جدید MinGW-w64 با پشتیبانی از C++17 استفاده کنید.

اجرا:

```bat
build.bat
```

فایل اجرایی در مسیر زیر ساخته می‌شود:

```text
build\mini.exe
```

برای اجرا:

```bat
build\mini.exe --version
```

### ساخت فایل EXE ویندوز از طریق لینوکس

بدون نیاز به کامپیوتر ویندوزی نیز می‌توانید Mini را برای ویندوز کامپایل کنید.

در Ubuntu یا Linux Mint:

```bash
sudo apt update
sudo apt install g++-mingw-w64-x86-64
```

سپس:

```bash
chmod +x build_windows.sh
./build_windows.sh
```

فایل اجرایی ویندوز در مسیر زیر ایجاد می‌شود:

```text
build/windows/mini.exe
```

این روش از MinGW-w64 نصب‌شده روی لینوکس استفاده می‌کند.

### macOS

ابزارهای توسعه خط فرمان Apple را نصب کنید:

```bash
xcode-select --install
```

سپس:

```bash
chmod +x build.sh
./build.sh
```

### ساخت با CMake

Mini از CMake نیز پشتیبانی می‌کند:

```bash
cmake -S . -B build-cmake
cmake --build build-cmake --config Release
```

---

## اجرای Mini

اجرای برنامه:

```bash
mini program.mini
```

باز کردن محیط تعاملی:

```bash
mini
```

نمایش راهنما:

```bash
mini --help
```

نمایش نسخه:

```bash
mini --version
```

غیرفعال کردن رنگ‌ها:

```bash
mini --nocolor program.mini
```

---

## نکات مربوط به سیستم‌عامل‌ها

Mini برای Windows، Linux و macOS پیاده‌سازی‌های مخصوص هر سیستم‌عامل دارد.

برخی قابلیت‌ها، به‌خصوص ورودی ترمینال، صفحه‌کلید، پلاگین‌های native و کتابخانه‌های اشتراکی، ممکن است بسته به سیستم‌عامل رفتار متفاوتی داشته باشند.

برای بهترین تجربه از یک ترمینال مدرن با پشتیبانی ANSI استفاده کنید.

---

## فلسفه Mini

Mini قرار نیست جایگزین C++، Python، Java یا زبان‌های برنامه‌نویسی شناخته‌شده دیگر شود.

هدف آن فراهم کردن تجربه‌ای ساده و لذت‌بخش از برنامه‌نویسی است؛ در عین حال که امکانات کافی برای ساخت پروژه‌های کاربردی را ارائه می‌دهد.

Mini می‌خواهد:

- یادگیری آسانی داشته باشد.
- خواندن و نوشتن آن آسان باشد.
- سبک باشد.
- قابلیت توسعه داشته باشد.
- برای مبتدیان مناسب باشد.
- برای پروژه‌های کوچک و متوسط کاربردی باشد.

---

## وضعیت توسعه

Mini همچنان در حال توسعه است.

با وجود امکانات و بهبودهای نسخه 5.0.0، ممکن است هنوز باگ‌هایی وجود داشته باشند.

گزارش باگ‌ها، پیشنهادها و مشارکت در توسعه پروژه مورد استقبال قرار می‌گیرند!

هنگام گزارش مشکل، موارد زیر را ذکر کنید:

- سیستم‌عامل
- نسخه Mini
- یک مثال کوچک برای بازتولید مشکل
- متن کامل خطا، در صورت وجود

---

## مشارکت در توسعه

مشارکت دیگران در توسعه Mini آزاد و خوشایند است!

شما می‌توانید با کارهای زیر به Mini کمک کنید:

- گزارش باگ‌ها
- بهبود مستندات
- ساخت مثال‌های آموزشی
- توسعه پلاگین‌های native
- پیشنهاد قابلیت‌های جدید
- بهبود سازگاری با سیستم‌عامل‌های مختلف

برای تغییرات بزرگ یا ناسازگار، بهتر است ابتدا یک Issue ایجاد کنید.

---

## سازندگان و قدردانی

- **سازنده پروژه:** [hirad31](https://github.com/hirad31)
- **ابزارهای هوش مصنوعیِ کمک‌کننده در توسعه:** [ChatGPT](https://chatgpt.com/) از OpenAI و [DeepSeek](https://www.deepseek.com/)

از ChatGPT و DeepSeek به‌عنوان ابزارهای هوش مصنوعیِ کمک‌کننده در روند توسعه Mini قدردانی می‌شود. سازنده و نگه‌دارنده اصلی پروژه **hirad31** است. این بخش به معنی مالکیت پروژه یا نگه‌داری انسانی توسط ابزارهای هوش مصنوعی نیست.

## مجوز

Mini تحت **MIT License** منتشر می‌شود.

برای جزئیات بیشتر فایل `LICENSE` را مطالعه کنید.

---

ساخته‌شده با ❤️ در C++ توسط [hirad31](https://github.com/hirad31) 🇮🇷
