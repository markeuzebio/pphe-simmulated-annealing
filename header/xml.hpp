#pragma once
// Parser XML mínimo, suficiente para os arquivos XHSTT das instâncias.
// Não trata namespaces, CDATA nem DTD. Sem dependências externas.

#include <cctype>
#include <cstring>
#include <fstream>
#include <initializer_list>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct NoXML {
    std::string nome;                           // nome da tag
    std::string texto;                          // texto direto do nó (sem espaços nas pontas)
    std::map<std::string, std::string> attr;    // atributos
    std::vector<NoXML> filhos;                  // nós filhos, na ordem do arquivo

    // Primeiro filho com esse nome (nullptr se não existir).
    const NoXML* filho(const std::string& n) const {
        for (const NoXML& f : filhos)
            if (f.nome == n) return &f;
        return nullptr;
    }

    // Primeiro filho com esse nome; lança erro se não existir.
    const NoXML& exigir(const std::string& n) const {
        const NoXML* f = filho(n);
        if (!f) throw std::runtime_error("XML: <" + nome + "> sem filho <" + n + ">");
        return *f;
    }

    // Todos os filhos com esse nome.
    std::vector<const NoXML*> filhosDe(const std::string& n) const {
        std::vector<const NoXML*> r;
        for (const NoXML& f : filhos)
            if (f.nome == n) r.push_back(&f);
        return r;
    }

    // Valor de um atributo ("" se não existir).
    std::string atributo(const std::string& n) const {
        auto it = attr.find(n);
        return it == attr.end() ? std::string() : it->second;
    }

    // Desce por uma sequência de nomes: raiz.caminho({"Instances", "Instance"}).
    const NoXML& caminho(std::initializer_list<const char*> nomes) const {
        const NoXML* atual = this;
        for (const char* n : nomes) atual = &atual->exigir(n);
        return *atual;
    }
};

class ParserXML {
public:
    explicit ParserXML(const std::string& conteudo) : s(conteudo) {}

    NoXML lerDocumento() {
        if (s.compare(0, 3, "\xEF\xBB\xBF") == 0) i = 3;   // pula BOM, se houver
        pularProlog();
        return lerNo();
    }

private:
    const std::string& s;
    size_t i = 0;

    bool fim() const { return i >= s.size(); }
    bool comeca(const char* t) const { return s.compare(i, std::strlen(t), t) == 0; }

    void pularEspacos() {
        while (!fim() && std::isspace(static_cast<unsigned char>(s[i]))) ++i;
    }

    void pularAte(const char* marca) {
        size_t p = s.find(marca, i);
        if (p == std::string::npos)
            throw std::runtime_error(std::string("XML malformado: faltou '") + marca + "'");
        i = p + std::strlen(marca);
    }

    // Pula <?xml ... ?>, comentários e <!DOCTYPE ...> antes da raiz.
    void pularProlog() {
        for (;;) {
            pularEspacos();
            if (comeca("<?")) pularAte("?>");
            else if (comeca("<!--")) pularAte("-->");
            else if (comeca("<!")) pularAte(">");
            else break;
        }
    }

    std::string lerNome() {
        size_t ini = i;
        while (!fim() && !std::isspace(static_cast<unsigned char>(s[i])) &&
               s[i] != '>' && s[i] != '/' && s[i] != '=')
            ++i;
        return s.substr(ini, i - ini);
    }

    static std::string aparar(const std::string& t) {
        size_t a = 0, b = t.size();
        while (a < b && std::isspace(static_cast<unsigned char>(t[a]))) ++a;
        while (b > a && std::isspace(static_cast<unsigned char>(t[b - 1]))) --b;
        return t.substr(a, b - a);
    }

    static void trocar(std::string& t, const std::string& de, const std::string& para) {
        for (size_t p = t.find(de); p != std::string::npos; p = t.find(de, p + para.size()))
            t.replace(p, de.size(), para);
    }

    static std::string decodificar(std::string t) {
        trocar(t, "&lt;", "<");
        trocar(t, "&gt;", ">");
        trocar(t, "&quot;", "\"");
        trocar(t, "&apos;", "'");
        trocar(t, "&amp;", "&");   // por último, para não decodificar duas vezes
        return t;
    }

    NoXML lerNo() {
        if (fim() || s[i] != '<') throw std::runtime_error("XML malformado: esperava '<'");
        ++i;
        NoXML no;
        no.nome = lerNome();

        // atributos até '>' ou '/>'
        for (;;) {
            pularEspacos();
            if (fim()) throw std::runtime_error("XML malformado: fim inesperado em <" + no.nome + ">");
            if (s[i] == '/') { pularAte(">"); return no; }        // <tag ... />
            if (s[i] == '>') { ++i; break; }
            std::string chave = lerNome();
            if (chave.empty()) throw std::runtime_error("XML malformado: atributo inválido em <" + no.nome + ">");
            pularEspacos();
            if (fim() || s[i] != '=') throw std::runtime_error("XML malformado: faltou '=' em <" + no.nome + ">");
            ++i;
            pularEspacos();
            char aspas = s[i++];
            size_t ini = i;
            while (!fim() && s[i] != aspas) ++i;
            no.attr[chave] = decodificar(s.substr(ini, i - ini));
            ++i;
        }

        // conteúdo: texto, comentários e filhos até </tag>
        for (;;) {
            size_t ini = i;
            while (!fim() && s[i] != '<') ++i;
            no.texto += s.substr(ini, i - ini);
            if (fim()) throw std::runtime_error("XML malformado: <" + no.nome + "> não foi fechado");
            if (comeca("</")) { pularAte(">"); break; }
            if (comeca("<!--")) { pularAte("-->"); continue; }
            no.filhos.push_back(lerNo());
        }
        no.texto = aparar(decodificar(no.texto));
        return no;
    }
};

inline NoXML lerArquivoXML(const std::string& arquivo) {
    std::ifstream in(arquivo, std::ios::binary);
    if (!in) throw std::runtime_error("Não consegui abrir: " + arquivo);
    std::stringstream buf;
    buf << in.rdbuf();
    std::string conteudo = buf.str();
    return ParserXML(conteudo).lerDocumento();
}
