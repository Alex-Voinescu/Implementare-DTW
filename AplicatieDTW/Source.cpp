#include "HTMLgenerator.h";

//struct punct {
//	int x;
//	int y;
//};
void alocare(double**& mat, int linii, int coloane)
{
	mat = new double* [linii];
	for (int i = 0; i < linii; i++)
		mat[i] = new double[coloane];
}
void dealocare(double**& mat, int linii)
{
	for (int i = 0; i < linii; i++)
		delete mat[i];
	delete mat;
}
void citire(std::vector<punct>& sec1, std::vector<punct>& sec2)
{
	int n, m;
	punct element;
	std::ifstream fisier("fisier.in");
	fisier >> n;
	for (int i = 0; i < n; i++)
	{
		fisier >> element.x>>element.y;
		sec1.push_back(element);
	}
	fisier >> m;
	for (int i = 0; i < m; i++)
	{
		fisier >> element.x >> element.y;
		sec2.push_back(element);
	}
	fisier.close();
}
double distanta(punct a, punct b)
{
	int deltaX = (a.x-b.x);
	int deltaY = (a.y - b.y);

	return sqrt(deltaX * deltaX + deltaY * deltaY);
}
void formareMatriceDistante(double **&matDist, std::vector<punct>& sec1, std::vector<punct>& sec2)
{
	alocare(matDist, sec1.size(), sec2.size());
	for (int i = 0; i < sec1.size(); i++)
		for (int j = 0; j < sec2.size(); j++)
		{
			matDist[i][j]=distanta(sec1[i], sec2[j]);
			
		}	
}

void calculMatriceCost(double**& matCost, double**& matDist, int nrLinii, int nrColoane)
{
	alocare(matCost, nrLinii, nrColoane);
	matCost[0][0] = matDist[0][0];
	for (int i = 1; i < nrLinii; i++)
		matCost[i][0] = matDist[i][0]+matCost[i-1][0];
	for (int j = 1; j < nrColoane; j++)
		matCost[0][j] = matDist[0][j]+matCost[0][j-1];
	for(int i=1;i<nrLinii;i++)
		for (int j = 1; j < nrColoane; j++)
		{
			matCost[i][j] = matDist[i][j]+std::min(matCost[i - 1][j],std::min(matCost[i][j - 1], matCost[i - 1][j - 1]));
		}
}

void traseuOptim(std::vector<std::pair<int, int>>& drumOptim, double**& matCost, int nrLinii, int nrColoane)
{
	int i = nrLinii - 1;
	int j = nrColoane - 1;
	drumOptim.push_back({ i,j });
	while (i > 0 || j > 0)
	{
		if (i == 0)
		{
			j--;
		}
		else if (j == 0)
		{
			i--;
		}
		else
		{
			if (matCost[i - 1][j] <= matCost[i][j - 1] && matCost[i - 1][j] <= matCost[i - 1][j - 1]) {
				i--; 
			}
			else if (matCost[i][j - 1] <= matCost[i - 1][j] && matCost[i][j - 1] <= matCost[i - 1][j - 1]) {
				j--; 
			}
			else {
				i--;
				j--; 
			}
		}
		drumOptim.push_back({ i, j });
	}
}

int main()
{
	std::vector<punct> sec1, sec2;
	double** matDist, **matCost;
	std::vector<std::pair<int, int>> drumOptim;
	citire(sec1, sec2);
	formareMatriceDistante(matDist, sec1, sec2);
	calculMatriceCost(matCost, matDist, sec1.size(), sec2.size());
	traseuOptim(drumOptim, matCost, sec1.size(), sec2.size());
	genereazaHTML("output.html", matCost, sec1.size(), sec2.size(), drumOptim,matDist,sec1,sec2);
	dealocare(matDist, sec1.size());
	dealocare(matCost, sec1.size());
	
	return 0;
}