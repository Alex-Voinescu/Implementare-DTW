#include "HTMLgenerator.h"; 

void genereazaHTML(const std::string& numeFisier, double**& matCost,int nrLinii,int nrColoane,const std::vector<std::pair<int, int>>& path,double**& matDist,const std::vector<punct>& sec1, const std::vector<punct>& sec2)
{
    std::ofstream fisierHTML(numeFisier);
    if (!fisierHTML.is_open()) 
    {
        std::cerr << "Nu s-a putut crea fisierul HTML: " << numeFisier << "\n";
        return;
    }

   
    fisierHTML << "<!DOCTYPE html>\n"
        << "<html lang=\"ro\">\n"
        << "<head>\n"
        << "<meta charset = \"UTF-8\">"
        << "<meta name = \"viewport\" content = \"width=device-width, initial-scale=1.0\">"
        << "<title>Prezentare DTW</title>\n"
        << "<link rel='stylesheet' href='HTMLgenerator.css'>\n"
        << "</head>\n"
        << "<body>\n";

    fisierHTML << "<h1>Prezentare algoritm Dynamic Time Warping (DTW)</h1>\n"
        << "<p>Dynamic Time Warping (DTW) este un algoritm utilizat pentru \n"
        << "a masura similaritatea intre doua secvente temporale care pot varia in lungime \n"
        << "sau pot avea variatii temporale. Acesta cauta cea mai buna aliniere intre doua secvente. </p>\n";

    fisierHTML << "<p>Mai jos sunt pasii urmati pentru a putea implementa un astfel de algoritm: </p>\n"
        << "<h2>Date de intrare:</h2> \n"
        << "<p>Se dau doua secvente de lungimi arbirar alese, date prin coordonatele punctelor in sistemul xOy \n";

    fisierHTML << std::fixed << std::setprecision(2);

    fisierHTML << "<div class=\"secvente-container\">\n";
    fisierHTML << "<div class=\"secventa\">\n";
    fisierHTML << "<h2>Secventa 1</h2>\n";
    fisierHTML << "<table class=\"secventa1\">\n";
    fisierHTML << "<tr><th>Index</th><th>X</th><th>Y</th></tr>\n";
    for (int i = 0; i < sec1.size(); i++) {
        fisierHTML << "<tr><td>" << i + 1 << "</td><td>" << sec1[i].x << "</td><td>" << sec1[i].y << "</td></tr>\n";
    }
    fisierHTML << "</table>\n";
    fisierHTML << "</div>\n";
    fisierHTML << "<div class=\"secventa\">\n";
    fisierHTML << "<h2>Secventa 2</h2>\n";
    fisierHTML << "<table class=\"secventa2\">\n";
    fisierHTML << "<tr><th>Index</th><th>X</th><th>Y</th></tr>\n";
    for (int i = 0; i < sec2.size(); i++) {
        fisierHTML << "<tr><td>" << i + 1 << "</td><td>" << sec2[i].x << "</td><td>" << sec2[i].y << "</td></tr>\n";
    }
    fisierHTML << "</table>\n";

    fisierHTML << "</div>\n";
    fisierHTML << "</div>\n";

    fisierHTML << "<h1>Matricea Distantelor</h1>\n";
        
    fisierHTML << "<table>\n";
    for (int i = 0; i < nrLinii; i++)
    {
        fisierHTML << "  <tr>\n";
        for (int j = 0; j < nrColoane; j++)
        {
            fisierHTML << "    <td>" << matDist[i][j] << "</td>\n";
        }
        fisierHTML << "  </tr>\n";
    }
    fisierHTML << "</table>\n";
    fisierHTML<< "<p>Aceasta matrice contine distantele brute punct-cu-punct, folosind distanta Euclidiana</p>\n"
        << "<p>Scop: este utilizata pentru a crea matricea costurilor \n";

    fisierHTML << "<h1>Matricea Costurilor</h1>\n";
    fisierHTML << "<table>\n";
    for (int i = 0; i < nrLinii; i++)
    {
        fisierHTML << "  <tr>\n";
        for (int j = 0; j < nrColoane; j++)
        {
            fisierHTML << "    <td>" << matCost[i][j] << "</td>\n";
        }
        fisierHTML << "  </tr>\n";
    }
    fisierHTML << "</table>\n";
    fisierHTML << "<p>Scop: Crearea matricei de cost in care fiecare element reprezinta costul minim \n"
        <<"pentru a ajunge la un punct(i, j) al secventelor.Se foloseste recurenta pentru a gasi cel mai \n"
        <<"mic cost pentru fiecare pozitie. \n";
    fisierHTML << "<h1>Traseul optim de aliniere a celor 2 secvente</h1>\n";
    fisierHTML << "<table>\n";
    for (int i = 0; i < nrLinii; i++) 
    {
        fisierHTML << "  <tr>\n";
        for (int j = 0; j < nrColoane; j++) 
        {
            
            bool isOnPath = false;
            for (const auto& p : path) {
                if (p.first == i && p.second == j) 
                {
                    isOnPath = true;
                    break;
                }
            }
            if (isOnPath) 
            {
                fisierHTML << "    <td class='path'>" << matCost[i][j] << "</td>\n";
            }
            else 
            {
                fisierHTML << "    <td>" << matCost[i][j] << "</td>\n";
            }
        }
        fisierHTML << "  </tr>\n";
    }
    fisierHTML << "</table>\n";

   
    fisierHTML << "<p>Elementele evidentiate apartin traseului optim calculat pe matricea costurilor.</p>\n"
        <<"<p>Elementul de pe ultima linie si ultima coloana reprezinta \n"
        <<"costul minim pentru aliniearea celor doua secvente: "<<matCost[nrLinii-1][nrColoane-1]<<"</p> \n"
        << "<p>Cu observatia ca daca avem:</p> \n"
        << "<p>1.Deplasare pe verticala => Stergere</p> \n"
        << "<p>2.Deplasare pe orizontala => Inserare</p> \n"
        << "<p>3.Deplasare pe diagonala => Potrivire</p> \n";

  
    fisierHTML << "</body>\n"
        << "</html>\n";

    fisierHTML.close();
}