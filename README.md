# Steganography in C

## Overview

A command-line steganography application developed in C that hides secret text files within BMP images and retrieves them through a decoding process.

The project uses BMP image data to embed secret file information, including a magic string, file extension, file size, and secret file contents. It demonstrates file handling, bitwise manipulation, command-line argument processing, and structured encoding and decoding operations in C.

## Features

- **Encoding:** Conceals a secret text file within a BMP image.
- **Decoding:** Extracts the hidden file from the encoded BMP image.
- **File Validation:** Validates source image, secret file, and output image arguments.
- **Capacity Check:** Verifies whether the source image has sufficient capacity to store the secret file.
- **Metadata Encoding:** Encodes the magic string, secret file extension, and file size.
- **File Handling:** Reads and writes image and secret file data using file operations.
- **Command-Line Interface:** Performs encoding and decoding through command-line arguments.

## How It Works

### Encoding

The encoding process embeds the secret file into a BMP image.

1. Validates the command-line arguments and input files.
2. Checks whether the source BMP image has sufficient capacity.
3. Copies the BMP header into the output image.
4. Encodes the magic string.
5. Encodes the secret file extension.
6. Encodes the secret file size.
7. Encodes the secret file contents.
8. Copies the remaining image data.

The resulting BMP image contains the hidden information.

### Decoding

The decoding process retrieves the hidden information from the encoded BMP image.

1. Validates the decoding arguments.
2. Opens the encoded BMP image and output file.
3. Decodes and verifies the magic string.
4. Extracts the secret file extension.
5. Retrieves the secret file size.
6. Extracts the secret file data.
7. Writes the recovered data into the output file.

## How to Use

### Prerequisites

- GCC compiler
- Linux environment or WSL
- BMP image file
- Secret text file for encoding

### 1. Compile the Program

Navigate to the project directory and compile the source files:

```bash
gcc *.c -o stego
```

### 2. Encoding a Secret File

Use the following command to hide a secret text file inside a BMP image:

```bash
./stego -e beautiful.bmp secret.txt stego.bmp
```

#### Command Breakdown

| Argument | Description |
|---|---|
| `./stego` | Executes the program |
| `-e` | Specifies encoding mode |
| `beautiful.bmp` | Source BMP image |
| `secret.txt` | Secret file to be hidden |
| `stego.bmp` | Output BMP image containing the hidden data |

During encoding, the program validates the files, checks image capacity, and embeds the secret data into the BMP image.

### 3. Decoding a Secret File

To retrieve the hidden information, execute:

```bash
./stego -d stego.bmp output.txt
```

#### Command Breakdown

| Argument | Description |
|---|---|
| `./stego` | Executes the program |
| `-d` | Specifies decoding mode |
| `stego.bmp` | Encoded BMP image |
| `output.txt` | Output file in which the decoded message is stored |

The program extracts the hidden information from the encoded image and writes the recovered message into `output.txt`.

### 4. View the Decoded Message

To view the recovered message in the terminal:

```bash
cat output.txt
```

This displays the decoded contents of the secret file.

## Technologies Used

- C Programming Language
- File Handling
- Bitwise Operators
- Command-Line Arguments
- BMP File Format
- Binary Data Manipulation

## Project Structure

```text
Steganography/
├── encode.c
├── decode.c
├── main.c
├── common.h
├── types.h
└── README.md
```

The file structure may vary depending on the implementation.

## Learning Outcomes

- Implemented file-based encoding and decoding operations in C.
- Applied bitwise manipulation to hide and retrieve data.
- Gained experience with command-line argument processing.
- Worked with binary file handling and the BMP file format.
- Implemented file validation and capacity checking.
- Developed a modular C application using multiple source files.

## Author

Developed as a C programming project exploring file-based steganography and low-level data manipulation.
