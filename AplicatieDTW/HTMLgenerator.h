#ifndef HTML_h
#define HTML_h
#include <iostream>
#include <fstream>
#include <vector>
#include <utility>
#include <iomanip> 

struct punct {
	int x;
	int y;
};

void genereazaHTML(const std::string& numeFisier, double**& matCost, int nrLinii, int nrColoane, const std::vector<std::pair<int, int>>& path, double**& matDist, const std::vector<punct>& sec1, const std::vector<punct>& sec2);


#endif
