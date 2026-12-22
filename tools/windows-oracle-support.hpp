#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <bcrypt.h>
#pragma comment(lib,"bcrypt.lib")
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <vector>
#include <memory>
#include <string>

static const uint8_t* mapped(const std::vector<uint8_t>& file,uint32_t va,size_t count) {
 if(file.size()<sizeof(IMAGE_NT_HEADERS32))throw std::runtime_error("Truncated PE headers");
 const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(file.data());
 if(dos->e_magic!=IMAGE_DOS_SIGNATURE||dos->e_lfanew<0||size_t(dos->e_lfanew)>file.size()-sizeof(IMAGE_NT_HEADERS32))throw std::runtime_error("Invalid PE header");
 const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(file.data()+dos->e_lfanew);
 if(nt->Signature!=IMAGE_NT_SIGNATURE||nt->FileHeader.Machine!=IMAGE_FILE_MACHINE_I386||nt->OptionalHeader.Magic!=IMAGE_NT_OPTIONAL_HDR32_MAGIC)throw std::runtime_error("Expected x86 PE32");
 const auto* sections=IMAGE_FIRST_SECTION(nt);
 for(unsigned i=0;i<nt->FileHeader.NumberOfSections;++i) {
  size_t sectionOffset=reinterpret_cast<const uint8_t*>(&sections[i])-file.data();
  if(sectionOffset>file.size()||sizeof(IMAGE_SECTION_HEADER)>file.size()-sectionOffset)throw std::runtime_error("Truncated section table");
  uint64_t start=uint64_t(nt->OptionalHeader.ImageBase)+sections[i].VirtualAddress;
  if(va>=start&&uint64_t(va)-start+count<=sections[i].SizeOfRawData) {
   uint64_t offset=sections[i].PointerToRawData+uint64_t(va)-start;
   if(offset>file.size()||count>file.size()-offset)throw std::runtime_error("Truncated code bytes");
   return file.data()+size_t(offset);
  }
 }
 throw std::runtime_error("Address not mapped by PE");
}
inline std::vector<uint8_t> loadRetail(const char* path) {
  std::ifstream input(path,std::ios::binary|std::ios::ate);if(!input)throw std::runtime_error("Cannot open supplied executable");
  auto length=input.tellg();if(length<0||length>64*1024*1024)throw std::runtime_error("Executable size out of range");
  std::vector<uint8_t> file(static_cast<size_t>(length));input.seekg(0);input.read(reinterpret_cast<char*>(file.data()),length);if(!input)throw std::runtime_error("Executable read failed");
  BCRYPT_ALG_HANDLE algorithm=nullptr;uint8_t digest[32];
  if(BCryptOpenAlgorithmProvider(&algorithm,BCRYPT_SHA256_ALGORITHM,nullptr,0)<0)throw std::runtime_error("SHA-256 unavailable");
  NTSTATUS status=BCryptHash(algorithm,nullptr,0,file.data(),ULONG(file.size()),digest,sizeof(digest));BCryptCloseAlgorithmProvider(algorithm,0);
  if(status<0)throw std::runtime_error("SHA-256 failed");
  char hex[65];for(unsigned i=0;i<32;++i)std::sprintf(hex+i*2,"%02x",digest[i]);
  if(std::strcmp(hex,"41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10"))throw std::runtime_error("Unsupported executable identity; no retail code executed");
 return file;
}
