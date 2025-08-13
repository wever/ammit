#include "core.h"
#include "readfiles.h"
#include "constants.h"
#include "mbar.h"

#include <QtDebug>


Core::Core(QString energyStr, QString v1Str, QString v2Str, QStringList filters, int nBins,
           QString umbrellaStr, double targetTemp, double dampWHAM, QString tempStr, bool isTempDependent, bool isGuessfk,
           const std::string units, int maxit, double etol):
    m_energyData(nullptr),
    m_enerReduced(nullptr),
    m_v1Data(nullptr),
    m_v2Data(nullptr),
    m_umbrellaData(nullptr),
    m_tempData(nullptr),
    m_fk(nullptr),
    m_Nk(nullptr),
    m_beta(nullptr),
    m_histEnergy(nullptr),
    m_histV1(nullptr),
    m_histV2(nullptr),
    m_nBins(nBins),
    m_isGuessfk(isGuessfk),
    m_targetTemp(targetTemp),
    m_dampWHAM(dampWHAM),
    m_maxIt(maxit),
    m_etol(etol),
    m_energyStr(energyStr),
    m_v1Str(v1Str),
    m_v2Str(v2Str),
    m_filters(filters),
    m_umbrellaStr(umbrellaStr),
    m_tempStr(tempStr),
    m_isTempDependent(isTempDependent),
    m_units(units)
{
    dir.setFilter(QDir::Files | QDir::NoSymLinks);
    dir.setNameFilters(m_filters);


}

Core::~Core()
{
    if (!(m_energyData == nullptr))
    {
        qDebug() << QString("Deallocating Energy Data");
        delete m_energyData;
    }
    if (!(m_enerReduced == nullptr))
    {
        qDebug() << QString("Deallocating Reduced Energy Data");
        delete m_enerReduced;
    }
    if (!(m_v1Data == nullptr))
    {
        qDebug() << QString("Deallocating Variable One Data");
        delete m_v1Data;
    }
    if (!(m_v2Data == nullptr))
    {
        qDebug() << QString("Deallocating Variable Two Data");
        delete m_v2Data;
    }
    if (!(m_umbrellaData == nullptr))
    {
        qDebug() << QString("Deallocating Umbrella Data");
        delete m_umbrellaData;
    }
    if (!(m_histEnergy == nullptr))
    {
        qDebug() << QString("Deallocating Energy Histogram");
        delete m_histEnergy;
    }
    if (!(m_histV1 == nullptr))
    {
        qDebug() << QString("Deallocating Variable One Histogram");
        delete m_histV1;
    }
    if (!(m_histV2 == nullptr))
    {
        qDebug() << QString("Deallocating Variable Two Histogram");
        delete m_histV2;
    }
    if (!(m_tempData == nullptr))
    {
        qDebug() << QString("Deallocating Temperature Data");
        delete m_tempData;
    }
    if (!(m_fk == nullptr))
    {
        qDebug() << QString("Deallocating Estimated Free-Energy Data");
        delete m_fk;
    }
    if (!(m_Nk == nullptr))
    {
        qDebug() << QString("Deallocating Nk Data");
        delete m_Nk;
    }
    if (!(m_beta == nullptr))
    {
        qDebug() << QString("Deallocating beta Data");
        delete m_beta;
    }
}

int Core::checkAllFiles()
{
    if ((checkInputFiles(m_energyStr)) != 0) return 1;
    qInfo() << "Checking energies file(s)...ok!";
    if (!m_v1Str.isEmpty()) {
        if ((checkInputFiles(m_v1Str)) != 0) return 1;
        qInfo() << "Checking variable One file(s)...ok!";
    }
    if (!m_v2Str.isEmpty()) {
        if ((checkInputFiles(m_v2Str)) != 0) return 1;
        qInfo() << "Checking variable Two file(s)...ok!";
    }
    if (!m_umbrellaStr.isEmpty()) {
        if ((checkInputFiles(m_umbrellaStr)) != 0) return 1;
        qInfo() << "Checking umbrella file(s)...ok!";
    }
    if (!m_tempStr.isEmpty() && m_isTempDependent) {
        if ((checkInputFiles(m_tempStr)) != 0) return 1;
        qInfo() << "Checking temperature file...ok!";
    }

    m_nTrajectory = checkData.at(0).count();

    int compare = checkData.at(0).count();

    for (int i = 1;  i < checkData.count(); ++i) {
        if (compare != checkData.at(i).count()) {
            std::cerr << "Something were wrong with files column!" << std::endl;
            std::cerr << "Probably there are different number of columns/rows in files!" << std::endl;
//            throw std::runtime_error("Probably there are different number of columns/rows in files!");
            return 1;
        }
    }

    int nCheck;
    if (!m_v2Str.isEmpty()) {
        nCheck = 3;
    }
    else if (!m_v1Str.isEmpty()) {
        nCheck = 2;
    }
    else {
        nCheck = 1;
    }

    for (int i = 1;  i < nCheck; ++i) {
        if (checkData.at(0) != checkData.at(i)) {
             std::cerr << "Something were wrong with files rows/columns!" << std::endl;
//            throw std::runtime_error("Something were wrong with files rows/columns!");
            return 1;
        }
    }

    m_nSnapshot = checkData.at(0).at(0);
    qDebug() <<  "$$$$$$$$$$$$$$$$$$$$$$$$$$$$" << m_nSnapshot << m_nTrajectory << checkData.at(0).count();

    return 0;
}

int Core::readAllFiles()
{
    if (!m_energyData) m_energyData = new Matrix2D<double>(m_nTrajectory, m_nSnapshot);
    if ((readInputFiles(m_energyStr, m_energyData)) != 0) return 1;
    qInfo() << "The energy file was read!";
    if (!m_v1Str.isEmpty()) {
        if (!m_v1Data) m_v1Data = new Matrix2D<double>(m_nTrajectory, m_nSnapshot);
        if ((readInputFiles(m_v1Str, m_v1Data)) != 0) return 1;
        qInfo() << "The variable one file was read!";
    }
    if (!m_v2Str.isEmpty()) {
        if (!m_v2Data) m_v2Data = new Matrix2D<double>(m_nTrajectory, m_nSnapshot);
        if ((readInputFiles(m_v2Str, m_v2Data)) != 0) return 1;
        qInfo() << "The variable two file was read!!";
    }

    if (!m_umbrellaStr.isEmpty()) {
        if (!m_umbrellaData) m_umbrellaData = new Matrix2D<double>(2, m_nSnapshot);
        if ((readInputFiles(m_umbrellaStr, m_umbrellaData)) != 0) return 1;
        qInfo() << "The umbrella file was read!";
    }

    if (!m_tempStr.isEmpty() && m_isTempDependent) {
        qInfo() << "Reading temperature file...";
        if (!m_tempData) m_tempData = new Matrix2D<double>(m_nTrajectory,1);
        if ((readInputFiles(m_tempStr, m_tempData)) != 0) return 1;
        qInfo() << "The temperature file was read!";
    }

    if (m_isTempDependent) {
        if (m_energyData->getRow() == m_tempData->getRow()) {
            calcMultiBeta();
        }
        else {
    //        throw std::runtime_error("Temperature file missing value (columns/rows)!");
            std::cerr << "Temperature file missing value (columns/rows)!" << std::endl;
            return 1;
        }
    }
    else {
        calcBeta();
    }
    return 0;
}

int Core::calcHistograms()
{
    if(m_histEnergy == nullptr) m_histEnergy = new Histogram(m_energyData, m_nBins);
    else throw std::runtime_error("Histogram energy already calculated!!!!");

    if(!m_v1Str.isEmpty()) {
        if(m_histV1 == nullptr) m_histV1 = new Histogram(m_v1Data, m_nBins);
        else throw std::runtime_error("Histogram V1 already calculated!!!!");
    }
    if(!m_v2Str.isEmpty()) {
    if (m_histV2 == nullptr) m_histV2 = new Histogram(m_v2Data, m_nBins);
    else throw std::runtime_error("Histogram V2 already calculated!!!!");
    }


    return 0;
}

int Core::makeReducedPotential()
{
    qDebug() << "Making Reduced Potentials: ";
    m_enerReduced = new Matrix2D<double>(m_energyData->getRow(), m_energyData->getCol()*m_nTrajectory);
    m_fk = new Matrix2D<double>(m_energyData->getRow());
    m_Nk = new Matrix2D<int>(m_energyData->getRow());

    for(int t=0; t < m_nTrajectory; ++t) {
        for(int t2=0; t2 < m_nTrajectory; ++t2) {
            for(int ss=0; ss < m_nSnapshot; ++ss) {
//                std::cout << "t: " << t << "\trow:" << m_enerReduced->getRow()  << "\tt2: " << t2 << "\tss: " << ss << "col:" << m_enerReduced->getCol() <<  std::endl;
                m_enerReduced->at(t,ss+m_nSnapshot*t2) = m_energyData->at(t2,ss)*m_beta->at(t);
            }
        }

    }

//    m_enerReduced->calcExtremum();

//    *(m_enerReduced) -= m_enerReduced->getMax();

    for (int i=390000; i < 390100; ++i) {
//        std::cout <<  m_enerReduced->at(39,i) << "\t" ;
    }

    return 0;
}

//int Core::calcFreeEnergy()
//{
//    translate2MinCols(m_enerReduced);
//    MBAR mbar = MBAR(m_enerReduced, m_Nk, m_fk);

//}

int Core::checkInputFiles(QString strPath)
{
    dir.setPath(strPath);
    checkDir(&dir);

    ReadFiles readInputFile(dir);
    if (readInputFile.checkData() != 0) {
        qDebug() << "Error Checking Data...!!!";
        return 1;
    }

    QVector<int> rowCheck = readInputFile.getVecSnapshot();
    checkData.append(rowCheck);

    return 0;

}

int Core::readInputFiles(QString strPath, Matrix2D<double> *m)
{
    dir.setPath(strPath);
    checkDir(&dir);

    ReadFiles readInputFile(dir);
    readInputFile.checkData();
    if (readInputFile.readFile(m) != 0) return 1;
    return 0;
}

int Core::checkDir(QDir *directory)
{
    QFileInfo checkIsFile(directory->absolutePath());

    if (checkIsFile.isFile()) {
        return 0;
    }
    else if (directory->isEmpty())
    {
        qInfo() << "The Folder " << directory->absolutePath() << "using filter "
                << m_filters << "is empty!";

        QStringList resetFilter;
        resetFilter << "*";
        directory->setNameFilters(resetFilter);
        qCritical() << "List Of Files In Directory...\n" << directory->entryList();
        throw std::runtime_error("Directory(filter) is empty.");
        return 1;
    }
    return 0;

}

void Core::translate2MinCols(Matrix2D<double> *m)
{
    Matrix2D<double> minCols = m->minCols();
    int NM = m_nTrajectory*m_nSnapshot;
    for(int r=0;r<m_nTrajectory;++r) {
        for(int k=0;k<NM;++k) {
            m->at(r,k) -= minCols.at(k);
        }
    }
}

void Core::calcMultiBeta()
{
    if (m_beta ==nullptr) {
        m_beta = new Matrix2D<double>(m_nTrajectory);

        double kB;

        if (m_units == "kj/mol") {
            kB = constants::kB_kJmol;
        }
        else if (m_units == "kcal/mol") {
            kB = constants::kB_kcalmol;
        }
        else if (m_units == "j/mol") {
            kB = constants::kB_Jmol;
        }
        else if (m_units == "cal/mol") {
            kB = constants::kB_calmol;
        }
        else if (m_units == "unitless") {
            kB = 1.0;
        }
        else {
            std::string errorMessage = std::string("Im not understand the units: "+ m_units+"!");
            throw std::runtime_error(errorMessage);
        }

    //    *(m_beta) = 1.0/ (*m_tempData);
    //    std::cout << "Calculating Beta!!" << m_tempData << std::endl;
        for (int i=0;i < m_nTrajectory; ++i) {
            if (m_tempData->at(i,0) == 0.0) {
                std::string errorMessage = std::string("Temperature equals 0K!!!");
                throw std::runtime_error(errorMessage);
            }
            if (m_tempData->at(i,0) < 0.0) {
                std::string errorMessage = std::string("I am not ready to work with negative temperature. Sorry!");
                throw std::runtime_error(errorMessage);
            }

            m_beta->at(i) = 1.0/(m_tempData->at(i,0)*kB);//m_tempData->at(i,0);
            m_betaTarget = 1.0/(m_targetTemp*kB);
        }
    }
    else {
        throw std::runtime_error("Beta already calculated!!!!");
    }
    std::cout << "BETA\n\n";
    std::cout << m_beta;
    std::cout << "TARGET BETA\n\n";
    std::cout << m_betaTarget;

}

void Core::calcBeta()
{
    if (m_beta ==nullptr) {
        m_beta = new Matrix2D<double>(m_nTrajectory);

        double kB;

        if (m_units == "kj/mol") {
            kB = constants::kB_kJmol;
        }
        else if (m_units == "kcal/mol") {
            kB = constants::kB_kcalmol;
        }
        else if (m_units == "j/mol") {
            kB = constants::kB_Jmol;
        }
        else if (m_units == "cal/mol") {
            kB = constants::kB_calmol;
        }
        else if (m_units == "unitless") {
            kB = 1.0;
        }
        else {
            std::string errorMessage = std::string("Im not understand the units: "+ m_units+"!");
            throw std::runtime_error(errorMessage);
        }

        if (m_targetTemp == 0.0) {
            std::string errorMessage = std::string("Temperature equals 0K!!!");
            throw std::runtime_error(errorMessage);
        }
        if (m_targetTemp < 0.0) {
            std::string errorMessage = std::string("I am not ready to work with negative temperature. Sorry!");
            throw std::runtime_error(errorMessage);
        }

        m_beta->fill(1.0/(m_targetTemp*kB));
        m_betaTarget = 1.0/(m_targetTemp*kB);
        std::cout << "BETA\n\n";
        std::cout << m_beta;
        std::cout << "TARGET BETA\n\n";
        std::cout << m_betaTarget;
    }
    else {
        throw std::runtime_error("Beta already calculated!!!!");
    }
}
