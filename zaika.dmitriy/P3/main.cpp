#include <iostream>
#include <fstream>

int cntColNsm(size_t n, size_t m, const int *mtx)
{
  int buff = 0;
  int res = m;

  for (size_t i = 0; i < m; ++i)
  {
    buff = mtx[i];
    for (size_t j = 1; j < n; ++j)
    {
      if (buff == mtx[j * m + i])
      {
        res--;
        break;
      }

      buff = mtx[j * m + i];
    }
  }

  return res;
}

int cntColMax(size_t n, size_t m, const int *mtx)
{
  if (n < 3 || m < 3)
  {
    return 0;
  }

  int res = (n - 2) * (m - 2);

  for (size_t i = 1; i < n - 1; ++i)
  {
    for (size_t j = 1; j < m - 1; ++j)
    {
      if (mtx[i * m + j] <= mtx[(i - 1) * m + j])
      {
        res--;
      }
      else if (mtx[i * m + j] <= mtx[(i + 1) * m + j])
      {
        res--;
      }
      else if (mtx[i * m + j] <= mtx[i * m + j - 1])
      {
        res--;
      }
      else if (mtx[i * m + j] <= mtx[i * m + j + 1])
      {
        res--;
      }
      else if (mtx[i * m + j] <= mtx[(i + 1) * m + j + 1])
      {
        res--;
      }
      else if (mtx[i * m + j] <= mtx[(i - 1) * m + j - 1])
      {
        res--;
      }
      else if (mtx[i * m + j] <= mtx[(i - 1) * m + j + 1])
      {
        res--;
      }
      else if (mtx[i * m + j] <= mtx[(i + 1) * m + j - 1])
      {
        res--;
      }
    }
  }

  return res;
}

int main(int n_of_args, char *args[])
{
  if (n_of_args < 4)
  {
    std::cerr << "Not enough arguments\n";
    return 1;
  }
  if (n_of_args > 4)
  {
    std::cerr << "Too many arguments\n";
    return 1;
  }

  std::ifstream mtxfile(args[2]);

  if (!mtxfile.is_open())
  {
    std::cerr << "Input file error\n";
    return 2;
  }

  int num = 0;
  size_t n = 0;
  size_t m = 0;
  size_t size = 0;
  const size_t SIZE = 10000;

  if (!(mtxfile >> n >> m))
  {
    std::cerr << "Incorrect matrix\n";
    return 2;
  }

  if (args[1][0] == '1' && args[1][1] == '\0')
  {
    int mtx[SIZE];

    while (mtxfile >> num)
    {
      mtx[size++] = num;
    }

    if (size != n * m || size > SIZE)
    {
      std::cerr << "Wrong matrix\n";
      return 2;
    }

    std::ofstream resfile(args[3]);

    if (!resfile.is_open())
    {
      std::cerr << "Output file error\n";
      return 2;
    }

    resfile << cntColNsm(n, m, mtx) << "\n" << cntColMax(n, m, mtx) << "\n";
    resfile.close();
  }
  else if (args[1][0] == '2' && args[1][1] == '\0')
  {
    size_t cap = 2;
    int *mtx = static_cast< int * >(malloc(cap * sizeof(int)));

    if (mtx == nullptr)
    {
      std::cerr << "Memory lack\n";
      return 3;
    }

    while (mtxfile >> num)
    {
      if (size == cap)
      {
        cap *= 2;
        mtx = static_cast< int * >(realloc(mtx, cap * sizeof(int)));
      }

      mtx[size++] = num;
    }

    if (size != n * m || size > SIZE)
    {
      free(mtx);
      std::cerr << "Wrong matrix\n";
      return 2;
    }

    std::ofstream resfile(args[3]);

    if (!resfile.is_open())
    {
      std::cerr << "Output file error\n";
      return 2;
    }

    resfile << cntColNsm(n, m, mtx) << "\n" << cntColMax(n, m, mtx) << "\n";
    resfile.close();

    free(mtx);
  }
  else
  {
    for (size_t i = 0; args[1][i] != '\0'; ++i)
    {
      if (!(args[1][i] >= '0' && args[1][i] <= '9') && args[1][0] != '-' && args[1][i] != '.')
      {
        std::cerr << "First parametr is not a number\n";
        return 1;
      }
    }

    std::cerr << "First parametr is out of range\n";
    return 1;
  }

  mtxfile.close();
  return 0;
}
