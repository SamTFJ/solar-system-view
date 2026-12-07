// saturno.cpp — o planeta Saturno: números, luas, textura e curiosidades.

#include "objects/planets/planetas.h"

Astro criarSaturno() {
    // raio e distância (cena); órbita e rotação (dias); inclinação do eixo (graus)
    Astro saturno = planeta("Saturno", "saturno.ppm", 1.2f, 30.0f, 10759.0f, 0.444f, 26.7f);
    // excentricidade; longitude do periélio e longitude média em J2000 (graus)
    orbitaReal(saturno, 0.057f, 92.43f, 49.94f);
    // diâmetro (km), distância do Sol (UA), gravidade (× a da Terra)
    dadosReais(saturno, 120536.0f, 9.537f, 1.07f);
    corNoMinimapa(saturno, 0.90f, 0.80f, 0.55f);
    // Anéis: de 1,1 a 2,3 raios de Saturno, mais ou menos como os anéis principais.
    saturno.raioAnelInterno = saturno.raio * 1.12f;
    saturno.raioAnelExterno = saturno.raio * 2.30f;
    saturno.arquivoTexturaAnel = caminhoTextura("anel_saturno.ppm");
    saturno.curiosidades = {
        "É menos denso que a água: flutuaria numa banheira gigante.",
        "Titã tem atmosfera densa e lagos de metano líquido.",
        "Encélado solta jatos de água pelo polo sul.",
    };
    saturno.luas.push_back(lua("Mimas", 0.06f, 3.0f, 0.942f, 0.75f, 0.75f, 0.75f, 0.0f));
    saturno.luas.push_back(lua("Encélado", 0.07f, 3.4f, 1.370f, 0.95f, 0.95f, 0.98f, 90.0f));
    saturno.luas.push_back(lua("Reia", 0.09f, 4.0f, 4.518f, 0.70f, 0.68f, 0.65f, 180.0f));
    saturno.luas.push_back(lua("Titã", 0.17f, 5.0f, 15.95f, 0.90f, 0.70f, 0.35f, 270.0f));
    return saturno;
}
