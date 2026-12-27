// kit.exe: used by the installers.  kit faro "<EuroScope folder>" "<folder with sector_patch.txt>"   |   kit airlines "<ICAO_Airlines.txt>" "<companhias.txt>"
#include <windows.h>
#include <shlobj.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <map>
#include <vector>
static int slen(const char *s) { return (int)strlen(s); }
static int scmp(const char *a, const char *b) { return strcmp(a, b); }
static bool istarts(const char *s, const char *p) { return _strnicmp(s, p, strlen(p)) == 0; }
static int stoi(const char *s) { return atoi(s); }
static char *SuNew(DWORD n) { return (char *)HeapAlloc(GetProcessHeap(), 0, n); }
static const char *SuEol(const char *p) { while (*p && *p != '\n') p++; return p; }
static void Sha256(const unsigned char *p, DWORD n, char *hex) {
    static const DWORD K[64] = { 0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2 };
    DWORD h[8] = { 0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19 }, w[64]; unsigned char t[128]; const DWORD full = n / 64, rest = n % 64, tail = rest < 56 ? 1 : 2;
    for (DWORD i = 0; i < 128; i++) t[i] = 0; for (DWORD i = 0; i < rest; i++) t[i] = p[full * 64 + i]; t[rest] = 0x80; { const DWORD e = tail * 64; t[e - 1] = (unsigned char)(n << 3); t[e - 2] = (unsigned char)(n >> 5); t[e - 3] = (unsigned char)(n >> 13); t[e - 4] = (unsigned char)(n >> 21); t[e - 5] = (unsigned char)(n >> 29); }
    const auto R = [](DWORD x, int k) { return (x >> k) | (x << (32 - k)); };
    for (DWORD b = 0; b < full + tail; b++) {
        const unsigned char *q = b < full ? p + b * 64 : t + (b - full) * 64; for (int i = 0; i < 16; i++) w[i] = ((DWORD)q[i * 4] << 24) | ((DWORD)q[i * 4 + 1] << 16) | ((DWORD)q[i * 4 + 2] << 8) | q[i * 4 + 3];
        for (int i = 16; i < 64; i++) { const DWORD x = w[i - 15], y = w[i - 2]; w[i] = w[i - 16] + (R(x, 7) ^ R(x, 18) ^ (x >> 3)) + w[i - 7] + (R(y, 17) ^ R(y, 19) ^ (y >> 10)); }
        DWORD v[8]; for (int i = 0; i < 8; i++) v[i] = h[i];
        for (int i = 0; i < 64; i++) { const DWORD x = v[7] + (R(v[4], 6) ^ R(v[4], 11) ^ R(v[4], 25)) + ((v[4] & v[5]) ^ (~v[4] & v[6])) + K[i] + w[i], y = (R(v[0], 2) ^ R(v[0], 13) ^ R(v[0], 22)) + ((v[0] & v[1]) ^ (v[0] & v[2]) ^ (v[1] & v[2])); v[7] = v[6]; v[6] = v[5]; v[5] = v[4]; v[4] = v[3] + x; v[3] = v[2]; v[2] = v[1]; v[1] = v[0]; v[0] = x + y; }
        for (int i = 0; i < 8; i++) h[i] += v[i];
    }
    for (int i = 0; i < 64; i++) hex[i] = "0123456789ABCDEF"[(h[i / 8] >> (28 - i % 8 * 4)) & 15]; hex[64] = 0;
}
struct SuOut { char *b; DWORD n, mx; bool bad; void ch(char c) { if (n < mx) b[n++] = c; else bad = true; } void add(const char *s, DWORD k) { while (k--) ch(*s++); } };
static int SuEsc(const char *s, int n, char *o) { int k = 0; for (int i = 0; i < n; i++) { if (s[i] == '\\' && i + 1 < n && (s[i + 1] == 't' || s[i + 1] == 'r' || s[i + 1] == '\\')) { i++; o[k++] = s[i] == 't' ? '\t' : s[i] == 'r' ? '\r' : '\\'; } else o[k++] = s[i]; } return k; }
static bool SuCo(const char *s, const char *e) {                        // "N037.01.03.679 W007.58.24.265"
    static const char *const F = "Hddd.dd.dd.ddd Hddd.dd.dd.ddd"; for (int i = 0; i < 29; i++) { if (s + i >= e) return false; const char c = s[i]; if (F[i] == 'd' ? c < '0' || c > '9' : F[i] == 'H' ? (i ? c != 'E' && c != 'W' : c != 'N' && c != 'S') : c != F[i]) return false; } return true;
}
static char *SuPatch(const char *s, DWORD sn, const char *p, DWORD &on) { const bool any = !on; DWORD dn = any ? sn + 400000 : on;   // aplica as alteracoes. 0 = nao deu
    DWORD nl = 1; for (DWORD i = 0; i < sn; i++) if (s[i] == '\n') nl++; DWORD *L = (DWORD *)SuNew((nl + 1) * 4); if (!L) return 0; L[0] = 0; { DWORD k = 1; for (DWORD i = 0; i < sn; i++) if (s[i] == '\n') L[k++] = i + 1; } L[nl] = sn + 1;
    SuOut o; o.b = SuNew(dn + 64); o.n = 0; o.mx = dn + 1; o.bad = !o.b; static char tx[70000], un[70000];
    for (int ln = 0; !o.bad && *p; ln++) {
        const char *q = SuEol(p), *e = q > p && q[-1] == '\r' ? q - 1 : q; const char *nx = *q ? q + 1 : q; if (ln < 3 || e == p) { p = nx; continue; }
        const char *f[2] = { 0, 0 }; const char *x = p; for (int i = 0; i < 2; i++) { while (x < e && *x != '\t') x++; if (x < e) f[i] = ++x; } const char t = *p; const DWORD a = f[0] ? (DWORD)stoi(f[0]) : 0;
        if (!f[0] || (t != 'L' && a >= nl) || e - p > 69000) { o.bad = true; break; }
        if (t == 'C') { const DWORD c = f[1] ? (DWORD)stoi(f[1]) : 0; if (!f[1] || a + c > nl) { o.bad = true; break; } for (DWORD j = a; j < a + c; j++) { o.add(s + L[j], L[j + 1] - 1 - L[j]); o.ch('\n'); } }
        else if (t == 'R') { o.add(s + L[a], L[a + 1] - 1 - L[a]); o.ch('\n'); }
        else if (t == 'T') {
            const char *v = s + L[a]; const DWORD vn = L[a + 1] - 1 - L[a]; DWORD at = 0; const char *z = f[1];
            while (z && z < e) { const char *ze = z; while (ze < e && *ze != '\t') ze++; const DWORD i1 = (DWORD)stoi(z); while (z < ze && *z != ',') z++; if (z < ze) z++; const DWORD i2 = (DWORD)stoi(z); while (z < ze && *z != ',') z++; if (z < ze) z++; if (i1 < at || i2 < i1 || i2 > vn) { o.bad = true; break; } o.add(v + at, i1 - at); const int k = SuEsc(z, (int)(ze - z), un); o.add(un, k); at = i2; z = ze < e ? ze + 1 : e; }
            if (o.bad) break; o.add(v + at, vn - at); o.ch('\n');
        } else if (t == 'L') {
            const char *ze = f[0]; while (ze < e && *ze != '\t') ze++; const int k = SuEsc(f[0], (int)(ze - f[0]), tx);
            for (int i = 0; i < k; i++) {
                if (tx[i] == '{' && i + 1 < k && tx[i + 1] == '{') {      // {{linha:qual}} = coordenadas que ja estao no sector original
                    int j = i + 2; DWORD r[2] = { 0, 0 }; int c = 0; bool ok = true; for (; j < k && tx[j] != '}'; j++) { if (tx[j] == ':') { if (++c > 1) ok = false; } else if (tx[j] >= '0' && tx[j] <= '9') r[c > 1 ? 1 : c] = r[c > 1 ? 1 : c] * 10 + (tx[j] - '0'); else ok = false; }
                    if (ok && c == 1 && j + 1 < k && tx[j + 1] == '}') { if (r[0] >= nl) { o.bad = true; break; } const char *g = s + L[r[0]], *ge = s + L[r[0] + 1] - 1; int w = -1; for (; g < ge; g++) if (SuCo(g, ge)) { if (++w == (int)r[1]) break; g += 28; } if (g >= ge) { o.bad = true; break; } o.add(g, 29); i = j + 1; continue; }
                }
                o.ch(tx[i]);
            }
            o.ch('\n');
        } else o.bad = true;
        p = nx;
    }
    HeapFree(GetProcessHeap(), 0, L); if (o.bad || (!any && o.n != dn + 1)) { if (o.b) HeapFree(GetProcessHeap(), 0, o.b); return 0; } on = o.n - 1; o.b[on] = 0; return o.b;   // sem o ultimo fim de linha
}
static void SuHead(const char *p, int ln, char *sha, DWORD &len) { sha[0] = 0; len = 0; while (ln-- && *p) { p = SuEol(p); if (*p) p++; } while (*p && *p != '\t' && *p != '\n') p++; if (*p != '\t') return; p++; int k = 0; while (k < 64 && *p > ' ') sha[k++] = *p++; sha[k] = 0; if (*p == '\t') len = (DWORD)stoi(p + 1); }

static char *rd(const std::string &p, DWORD &n) { FILE *f = fopen(p.c_str(), "rb"); n = 0; if (!f) return 0; fseek(f, 0, SEEK_END); n = (DWORD)ftell(f); fseek(f, 0, SEEK_SET); char *b = (char *)HeapAlloc(GetProcessHeap(), 8, n + 2); fread(b, 1, n, f); fclose(f); return b; }
static bool wr(const std::string &p, const char *b, DWORD n) { FILE *f = fopen(p.c_str(), "wb"); if (!f) return false; bool ok = fwrite(b, 1, n, f) == n; fclose(f); return ok; }
// The changes were made on one version of the sector file. lines.txt has a check value for every line they use, so that they can be found again
// in another version, even if the rest of the file is different. Nothing is written if the ground of Faro itself is different.
static unsigned crc(const char *p, size_t n) { unsigned c = ~0u; while (n--) { c ^= (unsigned char)*p++; for (int i = 0; i < 8; i++) c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1))); } return ~c; }
static bool shift(const char *s, DWORD sn, const std::string &pt, const char *ln, std::string &out) {
    std::vector<unsigned> h; std::vector<DWORD> at(1, 0); for (DWORD i = 0; i < sn; i++) if (s[i] == '\n') at.push_back(i + 1); at.push_back(sn + 1); const int nl = (int)at.size() - 1;
    for (int i = 0; i < nl; i++) { DWORD a = at[i], b = at[i + 1] - 1; if (b > a && s[b - 1] == '\r') b--; h.push_back(crc(s + a, b - a)); }
    struct W { int a, n; std::vector<std::pair<int, unsigned>> k; int d; }; std::vector<W> w; int total = 0;   // windows: first line, number of lines, (line, check value)
    for (const char *p = ln; *p;) { const char *e = SuEol(p); if (*p == 'W') { W x; x.d = 0; sscanf(p, "W\t%d\t%d", &x.a, &x.n); w.push_back(x); } else if (*p == 'N') total = atoi(p + 2); else if (*p >= '0' && *p <= '9' && !w.empty()) { int l; unsigned v; if (sscanf(p, "%d\t%x", &l, &v) == 2) w.back().k.push_back({ l, v }); } p = *e ? e + 1 : e; }
    int dr = 0; for (W &x : w) {
        bool f = false; for (int r = 0; r < nl && !f; r++) for (int g = 0; g < (r ? 2 : 1) && !f; g++) { const int d = dr + (g ? -r : r); bool ok = true; for (auto &q : x.k) { const int l = q.first + d; if (l < 0 || l >= nl || h[l] != q.second) { ok = false; break; } } if (ok) { x.d = d; dr = d; f = true; } } if (!f) return false;
    }
    const auto mp = [&](int l) { for (W &x : w) if (l >= x.a && l < x.a + x.n) return l + x.d; return -1; }; int n = 0; char b[80];
    for (size_t p = 0; p < pt.size(); n++) {
        size_t e = pt.find('\n', p); if (e == std::string::npos) e = pt.size(); std::string l = pt.substr(p, e - p); p = e + 1; if (n < 3 || l.empty()) { out += l + "\n"; continue; }
        if (l[0] == 'C') { int a, c; sscanf(l.c_str(), "C\t%d\t%d", &a, &c); int a2 = a ? mp(a) : 0, z = a + c - 1, z2 = mp(z); if (a2 < 0) { int q = mp(a - 1); if (q < 0) return false; a2 = q + 1; } if (z2 < 0) { if (z == total - 1) z2 = nl - 1; else { int q = mp(z + 1); if (q < 0) return false; z2 = q - 1; } } if (z2 < a2) return false; sprintf(b, "C\t%d\t%d", a2, z2 - a2 + 1); l = b; }
        else if (l[0] == 'T' || l[0] == 'R') { const int a = atoi(l.c_str() + 2), q = mp(a); if (q < 0) return false; size_t t = l.find('\t', 2); if (t == std::string::npos) t = l.size(); sprintf(b, "%c\t%d", l[0], q); l = b + l.substr(t); }
        size_t t = 0; if (l[0] == 'L') while ((t = l.find("{{", t)) != std::string::npos) { size_t c = l.find(':', t); if (c == std::string::npos) break; const int q = mp(atoi(l.c_str() + t + 2)); if (q < 0) return false; sprintf(b, "%d", q); l.replace(t + 2, c - t - 2, b); t += 4; }
        out += l + "\n";
    }
    return true;
}
static int faro(std::string es, std::string dir) {                      // 0 done, 2 no sector file, 3 files missing, 4 the ground of Faro is different, 5 cannot write
    DWORD pn, ln, dn, sn; char *pt = rd(dir + "\\sector_patch.txt", pn), *li = rd(dir + "\\sector_lines.txt", ln), sh[65], dh[65], hx[65]; if (!pt || !li || !istarts(pt, "LPFRPATCH")) return 3; SuHead(pt, 1, sh, sn); SuHead(pt, 2, dh, dn); if (!sn || !dn) return 3;
    WIN32_FIND_DATAA f, g; HANDLE h = FindFirstFileA((es + "\\LPPC-Package_*.sct").c_str(), &f); if (h == INVALID_HANDLE_VALUE) return 2; g = f; do if (strcmp(f.cFileName, g.cFileName) > 0) g = f; while (FindNextFileA(h, &f)); FindClose(h);   // the newest one
    DWORD z; char *s = rd(es + "\\" + g.cFileName, z); if (!s) return 2; Sha256((const unsigned char *)s, z, hx); char *o = 0; DWORD on = dn; std::string q; for (char *c = pt; *c; c++) if (*c != '\r') q += *c;
    if (z == sn && !scmp(hx, sh)) { o = SuPatch(s, z, q.c_str(), on); if (o) { Sha256((const unsigned char *)o, dn, hx); if (scmp(hx, dh)) o = 0; } }
    else { std::string t; on = 0; if (shift(s, z, q, li, t)) o = SuPatch(s, z, t.c_str(), on); }
    if (!o) return 4; return wr(es + "\\LPPC\\LPFR_Ground.sct", o, on) ? 0 : 5;
}
static bool code(const char *p) { for (int i = 0; i < 3; i++) if (p[i] < 'A' || p[i] > 'Z') return false; return p[3] == '\t'; }
static int airlines(const std::string &file, const char *add) {
    DWORD n, m; char *t = rd(file, n), *a = rd(add, m); if (!t) return 2; if (!a) return 3; std::map<std::string, std::string> nw; std::string o; int ch = 0;
    for (const char *p = a; *p;) { const char *e = SuEol(p), *q = e > p && e[-1] == '\r' ? e - 1 : e; const char *w = *p == '=' ? p + 1 : p; if (code(w)) nw[std::string(w, 3)] = std::string(p, q); p = *e ? e + 1 : e; }
    for (const char *p = t; *p;) { const char *e = SuEol(p), *q = e > p && e[-1] == '\r' ? e - 1 : e, *x = *e ? e + 1 : e; std::string l(p, q); if (code(p)) { auto i = nw.find(std::string(p, 3)); if (i != nw.end()) { if (i->second[0] == '=' && i->second.substr(1) != l) { l = i->second.substr(1); ch++; } nw.erase(i); } } o += l; o.append(q, x); p = x; }
    if (!o.empty() && o.back() != '\n') o += "\r\n"; for (auto &i : nw) { o += (i.second[0] == '=' ? i.second.substr(1) : i.second) + "\r\n"; ch++; }
    if (!ch) return 0; std::string bk = file + ".before"; if (GetFileAttributesA(bk.c_str()) == INVALID_FILE_ATTRIBUTES) wr(bk, t, n); return wr(file, o.data(), (DWORD)o.size()) ? 0 : 5;
}
int main(int c, char **v) {
    if (c == 4 && !strcmp(v[1], "faro")) return faro(v[2], v[3]); if (c == 4 && !strcmp(v[1], "airlines")) return airlines(v[2], v[3]);
    const bool pt = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_PORTUGUESE; char me[MAX_PATH]; GetModuleFileNameA(0, me, MAX_PATH); std::string d = me; d.resize(d.rfind('\\')); char es[MAX_PATH]; ExpandEnvironmentStringsA("%ProgramFiles(x86)%\\EuroScope", es, MAX_PATH); std::string e = es;
    if (GetFileAttributesA((e + "\\EuroScope.exe").c_str()) == INVALID_FILE_ATTRIBUTES) { CoInitialize(0); BROWSEINFOA b = { 0 }; b.lpszTitle = pt ? "Escolhe a pasta do EuroScope" : "Choose the EuroScope folder"; b.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE; LPITEMIDLIST l = SHBrowseForFolderA(&b); if (!l || !SHGetPathFromIDListA(l, es)) return 1; e = es; }
    const int r = faro(e, d); const char *T[6][2] = { { "Done. Open EuroScope.", "Feito. Abre o EuroScope." }, { "", "" }, { "No LPPC-Package .sct was found in the EuroScope folder. Install the LPPC package first.", "N\xe3o h\xe1 nenhum LPPC-Package .sct na pasta do EuroScope. Instala primeiro o pacote LPPC." }, { "Keep this program in the same folder as sector_patch.txt and sector_lines.txt.", "Deixa este programa na mesma pasta do sector_patch.txt e do sector_lines.txt." }, { "The ground of Faro is different in this sector file. Get the newest version of LPFR Airport Map.", "O ch\xe3o de Faro \xe9 diferente neste sector. Descarrega a vers\xe3o mais nova do LPFR Airport Map." }, { "Windows did not let it write. Right-click the program and choose Run as administrator.", "O Windows n\xe3o deixou gravar. Bot\xe3o direito no programa e Executar como administrador." } };
    MessageBoxA(0, T[r][pt], "LPFR Airport Map", r ? MB_ICONWARNING : MB_ICONINFORMATION); return r;
}
