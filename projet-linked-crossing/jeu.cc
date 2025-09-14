// jeu.cc   Lars Clausen,Luca Gubelmann V2 90% Lars / 10% Luca
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <set>

#include <iomanip>
#include "jeu.h"

using namespace std;

bool scoreCheck(const string &scoreLine, Jeu &jeu);
bool handleParticuleBlock(const vector<string> &lines, size_t &i, Jeu &jeu);
bool handleFaiseurBlock(const vector<string> &lines, size_t &i, Jeu &jeu);
bool handleChaineBlock(const vector<string> &lines, size_t &i, Jeu &jeu);
vector<FaiseurElement>getNeighbors(const Grid &grid, int i, int j);

bool parseConfigFile(const string &filename, Jeu &jeu){
    ifstream file(filename);
    if (file.fail()) return false;
    string scoreLine;
    vector<string> filteredLines = cleanFile(file, scoreLine);

    if (!scoreCheck(scoreLine, jeu)) {
        return false;
    }
    string mode = filteredLines.back();
    jeu.setMode(mode == "CONSTRUCTION" ? CONSTRUCTION : GUIDAGE);
    filteredLines.pop_back();

    int state(0);
    for (size_t i = 0; i < filteredLines.size(); ++i) {
        if (state == 0) {
            if (!handleParticuleBlock(filteredLines, i, jeu)) {
                return false;
            }
        } else if (state == 1) {
            if (!handleFaiseurBlock(filteredLines, i, jeu)) {
                return false;
            }
        } else if (state == 2) {
            if (!handleChaineBlock(filteredLines, i, jeu)) {
                return false;
            }
        }
        state++;
    }
    return true;
}


vector<string> cleanFile(ifstream &file, string &scoreLine){
    string line;
    vector<string> filteredLines;
    bool scoreData = true;
    while (getline(file >> ws, line)){
        if (line.empty() or line[0] == '#'){
            continue;
        }

        if (scoreData){
            scoreData = false;
            scoreLine = line;
        }
        else{
            filteredLines.push_back(line);
        }
    }
    return filteredLines;
}
bool scoreCheck(const string &scoreLine, Jeu &jeu){
    int score;
    try{
        score = stoi(scoreLine);
    }
    catch (...){
        return false;
    }
    if (!intervalCheck(score, score_max, 1)){
        cerr << message::score_outside(score);
        return false;
    }
    jeu.setScore(score);
    return true;
}

bool handleParticuleBlock(const std::vector<std::string> &lines, size_t &i, Jeu &jeu){
    int nbPart;
    try{
        nbPart = stoi(lines[i]);
    }
    catch (...){
        return false;
    }
    if (!intervalCheck(nbPart, nb_particule_max)){
        cerr << message::nb_particule_outside(nbPart);
        return false;
    }
    for (int j = 1; j <= nbPart; j++){
        if (!createParticule(lines[i + j], jeu)){
            return false;
        }
    }
    i += nbPart;
    return true;
}

bool handleFaiseurBlock(const std::vector<std::string> &lines, size_t &i, Jeu &jeu){
    int nbFas;
    try{
        nbFas = stoi(lines[i]);
    }
    catch (...){
        return false;
    }
    for (int j = 1; j <= nbFas; j++){
        if (!createFaiseur(lines[i + j], jeu)){
            return false;
        }
    }
    i += nbFas;
    return true;
}

bool handleChaineBlock(const std::vector<std::string> &lines, size_t &i, Jeu &jeu){
    int nbArt;
    try{
        nbArt = stoi(lines[i]);
    }
    catch (...){
        return false;
    }
    for (int j = 1; j <= nbArt; j++){
        if (!createChaine(lines[i + j], jeu)){
            return false;
        }
    }
    return true;
}

bool createParticule(const string &partData, Jeu &jeu){
    istringstream ss(partData);
    double x, y, angle, displacement;
    unsigned int count;
    ss >> x >> y >> angle >> displacement >> count;

    S2d pos = {x, y};
    if (!jeu.getArena().PdansC(pos)){
        cerr << message::particule_outside(pos.x, pos.y);
        return false;
    }
    Particule particule(pos, angle, displacement, count);
    if (!particule.checkValid()){
        return false;
    }
    jeu.addParticule(particule);
    return true;
}

bool createFaiseur(const string &fasData, Jeu &jeu){
    istringstream ss(fasData);
    double x, y, angle, displacement, radius;
    unsigned int nb_elements;
    ss >> x >> y >> angle >> displacement >> radius >> nb_elements;
    S2d pos = {x, y};
    Cercle faiseurCercle(pos, radius);
    if (!jeu.getArena().CdansCC(faiseurCercle)){
        cerr << message::faiseur_outside(pos.x, pos.y);
        return false;
    }
    size_t index = jeu.getFas().size();
    Faiseur faiseur(pos, angle, displacement, radius, nb_elements, index);
    faiseur.generateElements(jeu.getArena());
    if (!faiseur.checkValid()){
        return false;
    }
    jeu.addFaiseur(faiseur);
    return true;
}

bool createChaine(const string &chaineData, Jeu &jeu){

    istringstream ss(chaineData);
    double x, y;
    ss >> x >> y;
    S2d pos = {x, y};
    jeu.updateChaine(pos);
    if (!jeu.getChaine().checkValid()){
        return false;
    }
    return true;
}


vector<FaiseurElement> getNeighbors(
    const Grid &grid, int i, int j){

    vector<I2d> neighbors = grid.getNearCells({i, j});
    vector<FaiseurElement> faiseurList;

    for (auto n : neighbors){
        const GridCell &nextCell = grid.getCell(n.i, n.j);
        for (auto &faiseur : nextCell.getFaiseurs()){
            faiseurList.push_back(faiseur);
        }
    }
    return faiseurList;
}

void GridCell::addFaiseurElement(FaiseurElement faiseurElement){
    faiseurElements.push_back(faiseurElement);
    empty = false;
}
void GridCell::clear(){
    faiseurElements.clear();
    empty = true;
}


Grid::Grid(int rows, int cols, double size, const S2d &topleft) : 
    nbRows(rows), nbCols(cols),                                                              
    cellSize(size), origin(topleft),                                                                 
    cells(rows, std::vector<GridCell>(cols))
{}

void Grid::addFaiseurElement(Faiseur &faiseur, size_t elementIndex){
    const auto &element = faiseur.getElements()[elementIndex];
    I2d coords = getCellLocation(element.getOrigin().x, element.getOrigin().y);
    cells[coords.i][coords.j].addFaiseurElement(FaiseurElement{&faiseur,elementIndex});
}

void Grid::addFaiseur(Faiseur &faiseur){
    for (size_t i = 0; i < faiseur.getElements().size(); ++i){
        addFaiseurElement(faiseur, i);
    }
}

I2d Grid::getCellLocation(double x, double y){
    int row = static_cast<int>(((origin.y - y) / cellSize));
    int col = static_cast<int>(((x - origin.x) / cellSize));
    row = std::max(0, std::min(row, nbRows - 1));
    col = std::max(0, std::min(col, nbCols - 1));
    I2d coords = {row, col};
    return coords;
}
std::vector<I2d> Grid::getNearCells(const I2d &coords) const{
    std::vector<I2d> neighbors;
    for (int rowOffset = -1; rowOffset <= 1; ++rowOffset){
        for (int colOffset = -1; colOffset <= 1; ++colOffset){
            int i = coords.i + rowOffset;
            int j = coords.j + colOffset;

            if (i >= 0 && i < nbRows && j >= 0 && j < nbCols){
                neighbors.push_back({i, j});
            }
        }
    }
    return neighbors;
}
void Grid::clear(){
    for (int i(0); i < nbRows; ++i){
        for (int j(0); j < nbCols; ++j){
            cells[i][j].clear();
        }
    }
}

void Grid::clearProcessedInCell(GridCell &cell){
    vector<FaiseurElement> &elements = cell.getFaiseursRef();
    vector<FaiseurElement> remainingElements;

    for (const auto &element : elements){
        if (!element.faiseur->getPlannedMove().isProcessed){
            remainingElements.push_back(element);
        }
    }
    elements.clear();

    for (const auto &element : remainingElements){
        elements.push_back(element);
    }

    if (elements.empty()){
        cell.setEmpty(true);
    }
}

void Grid::clearProcessedFaiseurs(const set<I2d> &cellLocations){
    for (const auto &coords : cellLocations){
        clearProcessedInCell(cells[coords.i][coords.j]);
    }
}

Jeu::Jeu() : 
    arena({0, 0}, r_max),
    grid(static_cast<int>(std::ceil(2 * r_max / r_max_faiseur)),
    static_cast<int>(std::ceil(2 * r_max / r_max_faiseur)),
    r_max_faiseur,
    {-r_max, r_max}),
    score(0), mode(CONSTRUCTION), gameStatus(LOST)
{}

bool Jeu::test(const string &filename){
    if (!parseConfigFile(filename, *this)){
        return false;
    }
    updateGrid();
    if (!verifyGrid()){
        return false;
    }
    return true;
}

void Jeu::updateGrid(){
    grid.clear();
    for (auto &faiseur : faiseurs){
        grid.addFaiseur(faiseur);
    }
}

bool Jeu::verifyGrid(){
    vector<ChaineElement> chaineList = getChaineElements();
    for (int i(0); i < grid.getNumRows(); ++i){
        for (int j(0); j < grid.getNumCols(); ++j){
            const GridCell &cell = grid.getCell(i, j);
            if (cell.isEmpty()){
                continue;
            }
            vector<FaiseurElement> faiseurList= getNeighbors(grid, i, j);
            if (interFaiseurCollisons(faiseurList)){
                return false;
            }
            if (chaineFaiseurCollisons(chaineList, faiseurList)){
                return false;
            }
        }
    }
    return true;
}

bool Jeu::interFaiseurCollisons(vector<FaiseurElement> faiseurList){
    for (size_t i(0); i + 1 < faiseurList.size(); ++i){
        for (size_t j = i + 1; j < faiseurList.size(); ++j){
            auto [faiseurA, elementIdxA] = faiseurList[i];
            auto [faiseurB, elementIdxB] = faiseurList[j];
            if (faiseurA == faiseurB)
                continue;

            const Cercle &elementA = faiseurA->getElements()[elementIdxA];
            const Cercle &elementB = faiseurB->getElements()[elementIdxB];

            if (elementA.intersecteC(elementB)){

                size_t faiseurIdxA = faiseurA->getIndex();
                size_t faiseurIdxB = faiseurB->getIndex();
                cerr << message::faiseur_element_collision(
                    faiseurIdxA, elementIdxA,
                    faiseurIdxB, elementIdxB);
                return true;
            }
        }
    }
    return false;
}

bool Jeu::chaineFaiseurCollisons(
    vector<ChaineElement> chaineList, vector<FaiseurElement> faiseurList, 
        bool message){

    for (const auto &fasElements : faiseurList){
        const Cercle &fasCircle = 
                      fasElements.faiseur->getElements()[fasElements.elementIndex];

        for (const auto &ChaineElement : chaineList){
            if (fasCircle.PdansC(*ChaineElement.articulation)){
                if (message){
                    cerr << message::chaine_articulation_collision(
                        ChaineElement.elementIndex,
                        fasElements.faiseur->getIndex(),
                        fasElements.elementIndex);
                }
                return true;
            }
        }
    }
    return false;
}

void Jeu::clear(){

    particules.clear();
    faiseurs.clear();
    chaine.clear();
    grid.clear();
    score = 0;
    mode = CONSTRUCTION;
    gameStatus = LOST;
    butDef = false;
}

bool Jeu::saveToFile(const string &filename) const{
    ofstream out(filename);
    if (!out) return false;

    out << to_string(score) << "\n\n";

    out << particules.size() << "\n";
    for (const auto &p : particules){
        out << p.getPos().x << " " << p.getPos().y << " "
            << p.getAngle() << " " << p.getDis() << " "
            << p.getTime() << "\n";
    }
    out << "\n";

    out << faiseurs.size() << "\n";
    for (const auto &f : faiseurs){
        out << f.getPos().x << " " << f.getPos().y << " "
            << f.getAngle() << " " << f.getDis() << " "
            << f.getRadius() << " " << f.getNbe() << "\n";
    }
    out << "\n";

    const auto &arts = chaine.getArticulations();
    out << arts.size() << "\n";
    for (const auto &art : arts){
        out << art.x << " " << art.y << "\n";
    }
    out << "\n";

    out << (mode == CONSTRUCTION ? "CONSTRUCTION" : "GUIDAGE") << "\n";
    return true;
}

void Jeu::draw(){
    tools_draw_circle(arena.getOrigin(), arena.getRadius(), GREEN, false, GREY);
    for (auto p : particules){
        p.draw();
    }
    for (auto f : faiseurs){
        f.draw();
    }
    chaine.draw();
    if (butDef){
        tools_draw_circle(posBut , r_viz, BLACK, true, BLACK);
    }
}

bool Jeu::updateParticules(){
    vector<Particule> copy = particules;
    particules.clear();

    for (auto &particule : copy){
        particule.setTime(particule.getTime() + 1);

        if (particule.timeToSplit()){

            if (particules.size() < nb_particule_max - 1){

                S2d newPos = particule.getPos();
                double a = particule.getAngle();
                double d = particule.getDis();

                Particule p1(newPos, a + delta_split, d * coef_split, 0);
                Particule p2(newPos, a - delta_split, d * coef_split, 0);

                p1.updateParticulePos(getArena());
                p2.updateParticulePos(getArena());
                addParticule(p1);
                addParticule(p2);
            }
        }
        else if (particules.size() < nb_particule_max){
            particule.updateParticulePos(getArena());
            addParticule(particule);
        }
    }
    return true;
}

bool Jeu::updateFaiseurs(){
    for (auto &faiseur : faiseurs){
        faiseur.updatePlannedMove(getArena());
        if (!checkFaiseurHeadCollision(faiseur)){

            set<I2d> cellLocations = findCellLocations(faiseur);
            faiseur.executeMove(getArena());
            grid.clearProcessedFaiseurs(cellLocations);
            grid.addFaiseur(faiseur);
            faiseur.getPlannedMove().isProcessed = false;
        }
        if (checkFaiseurChaineCollision(faiseur)){
            return false;
        }
    }
    return true;
}

vector<ChaineElement> Jeu::getChaineElements(){
    vector<ChaineElement> chaineElements;
    vector<S2d> &articulations = chaine.getArticulations();

    for (size_t i = 0; i < articulations.size(); i++){
        chaineElements.push_back({&articulations[i], i});
    }
    return chaineElements;
}

vector<FaiseurElement> Jeu::getFaiseurElements(){
    vector<FaiseurElement> faiseurElements;
    for (size_t i = 0; i < faiseurs.size(); i++){
        for (size_t j = 0; j < faiseurs[i].getElements().size(); j++){
            faiseurElements.push_back({&faiseurs[i], j});
        }
    }
    return faiseurElements;
}

bool Jeu::checkFaiseurChaineCollision(Faiseur &faiseur){
    vector<ChaineElement> chaineElements = getChaineElements();

    vector<FaiseurElement> faiseurElements;
    for (size_t i = 0; i < faiseur.getElements().size(); i++){
        faiseurElements.push_back({&faiseur, i});
    }

    if (chaineFaiseurCollisons(chaineElements, faiseurElements,false)){
        clearChaine();
        return true;
    }
    return false;
}
set<I2d> Jeu::findCellLocations(const Faiseur &faiseur){
    set<I2d> uniqueCellLocations;

    for (const auto &element : faiseur.getElements()){
        I2d cellCoords = grid.getCellLocation(
                         element.getOrigin().x, element.getOrigin().y);

        uniqueCellLocations.insert(cellCoords);
    }
    return uniqueCellLocations;
}


bool Jeu::checkFaiseurHeadCollision(Faiseur &faiseur){
    HeadMovement head = faiseur.getPlannedMove();
    I2d cellCoords = grid.getCellLocation(head.nextPos.x, head.nextPos.y);
    vector<I2d> nearbyCells = grid.getNearCells(cellCoords);

    Cercle headCircle(head.nextPos, head.headRadius);

    for (const auto &cell : nearbyCells){
        const GridCell &gridCell = grid.getCell(cell.i, cell.j);

        if (gridCell.isEmpty()){
            continue;
        }

        for (const auto &faiseurElement : gridCell.getFaiseurs()){

            if (&faiseur == faiseurElement.faiseur){
                continue;
            }
            const Cercle &element =
                faiseurElement.faiseur->getElements()[faiseurElement.elementIndex];

            if (headCircle.intersecteC(element)){
                return true;
            }
        }
    }
    return false;
}

void Jeu::removePart(size_t index){

    if (index >= particules.size()) return;
    particules.erase(particules.begin() + index);
}

void Jeu::algoGuidage() {
    if (!butIntDef ) {
        return;   // pas besoin
    }
    vector<S2d>& currentChaine = chaine.getArticulations();
    if (currentChaine.size() < 2) { //besoin d'au moins un segment
        butIntDef = false;
        return;
    }
    vector<S2d> arts = currentChaine;     //copy si annulation
    S2d racine_pos = arts[0];
    const int iterations = 10;   // nb d'aller retour 
    for (int iter = 0; iter < iterations; ++iter) {
        // 1. effecteur --> racine
        arts.back() = butIntermediaireGuidage;
        // Calcule remontée vers la racine en conservant les longueurs entre arts
        for (int i = arts.size() - 2; i >= 0; --i) {
            S2d& p_i = arts[i];
            const S2d& p_i_plus_1 = arts[i+1];
            double segment_len = chaine.getSegLongs(i);
            
            Vecteur link_vec(p_i_plus_1, p_i);
            // Sa longueur tend vers segment_len donc on utilise epsil_zero
            if (link_vec.getNorme() < epsil_zero) {
                p_i = {p_i_plus_1.x, p_i_plus_1.y - segment_len};
            } else {
            // Pour trouver a quel niveau de la nouvelle leng se situe le nouveau point
                double scale = segment_len / link_vec.getNorme();
                p_i.x = p_i_plus_1.x + link_vec.getDx() * scale;
                p_i.y = p_i_plus_1.y + link_vec.getDy() * scale;
            }
        }
        // 2. racine --> effecteur
        arts[0] = racine_pos;
        // on a un delta de position de la racine et arts[0],
        // donc on déplace la racine vers la derniere pos trouver
        for (size_t i = 0; i < arts.size() - 1; ++i) {

            const S2d& p_i = arts[i];
            S2d& p_i_plus_1 = arts[i+1];
            double segment_long = chaine.getSegLongs(i);

            Vecteur link_vec(p_i, p_i_plus_1);    //au cas où 
            if (link_vec.getNorme() < epsil_zero) {
                p_i_plus_1 = {p_i.x, p_i.y + segment_long};
            } else {
                double scale = segment_long / link_vec.getNorme();
                p_i_plus_1.x = p_i.x + link_vec.getDx() * scale;
                p_i_plus_1.y = p_i.y + link_vec.getDy() * scale;
            }
        }
    }

    // inclusion des arts dans l'arène
    bool validChaine = true;
    for (size_t i = 1; i < arts.size(); ++i) {
        if (!arena.PdansC(arts[i],true)) {
            validChaine = false;
            break;
        }
    }

    if (validChaine){
        currentChaine = arts;
    }

    arts.clear();
    butIntDef = false;
}

void Jeu::setButGuidage(const S2d& but){
    posBut = but;
    butDef = true;
}

void Jeu::updateChaine(const S2d& pos){
    chaine.addArticulation(pos);
    if (chaine.getArticulations().size() ==1){
        Vecteur v(getArena().getOrigin(), pos);
        Vecteur  v_opp = v * -1.5;
        butDef = true;
        posBut = findArenaIntersection(v_opp, getArena());
    }
    if (mode == GUIDAGE) { 
        chaine.calculSegLongs();
    }                            
}

void Jeu::clearChaine(){
    chaine.clear();
    butDef = false;
}

bool Jeu::checkWin() {
    if (!butDef){
        return false;
    }
    Cercle captureArea(chaine.getArticulations().back(), r_capture);
    if (captureArea.PdansC(posBut, true)) {
        setStatus(WON);
        cout << "--- YOU WON! ---" << endl;
        return true;
    }
    return false;
}

void Jeu::guidageLogic(){
    algoGuidage();
    vector<ChaineElement> chaineElements = getChaineElements();
    vector<FaiseurElement> faiseurElements = getFaiseurElements();
    if(chaineFaiseurCollisons(chaineElements, faiseurElements,false)){
        clearChaine();
    }
    checkWin();
}

void Jeu::setMode( const Mode& newMode){
    mode = newMode;
    if (mode == GUIDAGE) chaine.calculSegLongs();
}

void Jeu::setButIntGuidage(const S2d& but){
    butIntermediaireGuidage = but;
    butIntDef = true;
}