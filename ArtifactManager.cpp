
#include "ArtifactManager.h"
#include <iostream>
#include <sstream>

ArtifactManager::ArtifactManager()
{
}

ArtifactManager::~ArtifactManager()
{
}

int ArtifactManager::tokenize(const std::string &line, std::string tokens[], int maxTokens) const
{
    std::istringstream iss(line);
    std::string tok;
    int count = 0;
    while (iss >> tok && count < maxTokens)
    {
        tokens[count++] = tok;
    }
    return count;
}

void ArtifactManager::parseAndExecute(const std::string &line)
{
    // TODO: read lines and execuıte each command
    // Print "Error: Unknown command" if command is not known
    std::string tokens[10];
    int count = tokenize(line, tokens, 10);
    if (count == 0) return;
    std::string command = tokens[0];
    if (command == "ADD_ARTIFACT") {
        handleAddArtifact(tokens, count);
    }
    else if (command == "REMOVE_ARTIFACT") {
        handleRemoveArtifact(tokens, count);
    }
    else if (command == "HIRE_RESEARCHER") {
        handleHireResearcher(tokens, count);
    }
    else if (command == "FIRE_RESEARCHER") {
        handleFireResearcher(tokens, count);
    }
    else if (command == "REQUEST") {
        handleRequest(tokens, count);
    }
    else if (command == "RETURN") {
        handleReturn(tokens, count);
    }
    else if (command == "RETURN_ALL") {
        handleReturnAll(tokens, count);
    }
    else if (command == "RESEARCHER_LOAD") {
        handleResearcherLoad(tokens, count);
    }
    else if (command == "MATCH_RARITY") {
        handleMatchRarity(tokens, count);
    }
    else if (command == "PRINT_UNASSIGNED") {
        handlePrintUnassigned(tokens, count);
    }
    else if (command == "PRINT_STATS") {
        handlePrintStats(tokens, count);
    }
    else if (command == "CLEAR") {
        handleClear(tokens, count);
    }
    else {
        std::cout << "Error: Unknown command '" << command << "'." << std::endl;
    }
}

// =================== COMMAND HANDLERS ===================

void ArtifactManager::handleAddArtifact(const std::string tokens[], int count)
{
    // Expected: ADD_ARTIFACT <id> <name> <rarity> <value>
    // TODO:
    // 1) Check parameter count.
    // 2) Convert <id>, <rarity>, <value> to integers.
    // 3) Create Artifact and attempt to insert into AVL tree.
    // 4) On success: print "Artifact <id> added."
    // 5) On duplicate: print appropriate error (as in the PDF).
    if (count != 5) return;
    Artifact artifact(std::stoi(tokens[1]), tokens[2], std::stoi(tokens[3]), std::stoi(tokens[4]));
    bool inserted = artifactTree.insertArtifact(artifact);
    if (!inserted) {
        std::cout << "Artifact already exists." << std::endl;
    }
    else {
        std::cout << "Artifact " << tokens[1] << " added." << std::endl;
    }
}

void ArtifactManager::handleRemoveArtifact(const std::string tokens[], int count)
{
    // Expected: REMOVE_ARTIFACT <id>
    // TODO:
    // 1) Parse id.
    // 2) Find artifact in AVL; if not found, print error.
    // 3) If artifact is assigned , find researcher and
    //    remove artifact from their list.
    // 4) Remove artifact from AVL; print success or error message.
    if (count != 2) return;
    ArtifactNode* artifact = artifactTree.findArtifact(std::stoi(tokens[1]));
    if (artifact == nullptr) {
        std::cout << "Error: Artifact not found." << std::endl;
    }
    else {
        if (artifact->data.assignedToName != "") {
            ResearcherNode* researcher = researcherTree.findResearcher(artifact->data.assignedToName);
            if (researcher != nullptr) {
                researcher->data.removeArtifact(artifact->data.artifactID);
            }
        }
        artifactTree.removeArtifact(artifact->data.artifactID);
        std::cout << "Artifact " << tokens[1] << " removed." << std::endl;
    }
}

void ArtifactManager::handleHireResearcher(const std::string tokens[], int count) {
    // Expected: HIRE_RESEARCHER <name> <capacity>
    // TODO:
    // 1) Parse name and capacity.
    // 2) Create Researcher and insert into RedBlackTree.
    // 3) On success: "Researcher <name> hired."
    // 4) On duplicate: error message.
    if (count != 3) return;
    Researcher researcher(tokens[1], std::stoi(tokens[2]));
    bool inserted = researcherTree.insertResearcher(researcher);
    if (!inserted) {
        std::cout << "Error: Researcher already exists." << std::endl;
    }
    else {
        std::cout << "Researcher " << tokens[1] << " hired." << std::endl;
    }
}

void ArtifactManager::handleFireResearcher(const std::string tokens[], int count)
{
    // Expected: FIRE_RESEARCHER <name>
    // TODO:
    // 1) Find researcher by name. If not found, print error.
    // 2) For each artifact ID in their assignment list:
    //      - clear assignedToName in AVL.
    // 3) Remove researcher from RBT.
    // 4) Print success message.
    if (count != 2) return;
    ResearcherNode* researcher = researcherTree.findResearcher(tokens[1]);
    if (researcher != nullptr) {
        for (int i = 0; i < researcher->data.numAssigned; i++) {
            artifactTree.clearAssignedTo(researcher->data.assignedArtifacts[i]);
        }
        researcherTree.removeResearcher(researcher->data.fullName);
        std::cout << "Researcher " << tokens[1] << " fired." << std::endl;
    }
    else {
        std::cout << "Error: Researcher not found." << std::endl;
    }
}

void ArtifactManager::handleRequest(const std::string tokens[], int count)
{
    // Expected: REQUEST <researcherName> <artifactID>
    // TODO:
    // 1) Find researcher by name; error if missing.
    // 2) Find artifact by ID; error if missing.
    // 3) Check artifact is unassigned; error if already assigned.
    // 4) Check researcher capacity; error if at full capacity.
    // 5) On success: add artifact to researcher list AND set assignedToName in AVL.
    //    Print "Artifact <id> assigned to <name>."
    if (count != 3) return;

    ResearcherNode* researcher = researcherTree.findResearcher(tokens[1]);
    ArtifactNode* artifact = artifactTree.findArtifact(std::stoi(tokens[2]));

    if (researcher == nullptr) {
        std::cout << "Error: Researcher not found." << std::endl;
        return;
    }
    if (artifact == nullptr) {
        std::cout << "Error: Artifact not found." << std::endl;
        return;
    }
    if (artifact->data.assignedToName != "") {
        std::cout << "Error: Artifact already assigned." << std::endl;
        return;
    }
    if (!researcher->data.addArtifact(artifact->data.artifactID)) {
        std::cout << "Error: Researcher " << tokens[1] << " is at full capacity." << std::endl;
        return;
    }
    artifactTree.setAssignedTo(std::stoi(tokens[2]), tokens[1]);
    artifact->data.updateValueBasedOnUsage();

    std::cout << "Artifact " << tokens[2] << " assigned to " << tokens[1] << "." << std::endl;
}

void ArtifactManager::handleReturn(const std::string tokens[], int count)
{
    // Expected: RETURN <researcherName> <artifactID>
    // TODO:
    // 1) Validate existence of researcher and artifact.
    // 2) Check that artifact.assignedToName == researcherName.
    // 3) If not, print error.
    // 4) Otherwise, remove artifact from researcher list, clear assignedToName in AVL.
    //    Print "Artifact <id> returned by <name>."
    if (count != 3) return;

    ResearcherNode* researcher = researcherTree.findResearcher(tokens[1]);
    ArtifactNode* artifact = artifactTree.findArtifact(std::stoi(tokens[2]));
    if (artifact == nullptr) {
        std::cout << "Error: Researcher not found." << std::endl;
        return;
    }
    if (researcher == nullptr) {
        std::cout << "Error: Researcher not found." << std::endl;
        return;
    }
    if (artifact->data.assignedToName != tokens[1]) {
        std::cout << "Error: Artifact hasn't assigned to researcher " << tokens[1] << "." << std::endl;
    }
    else {
        researcher->data.removeArtifact(artifact->data.artifactID);
        artifact->data.assignedToName = "";
        artifact->data.updateValueBasedOnUsage();
        std::cout << "Artifact " << tokens[2] << " returned by " << tokens[1] << "." << std::endl;
    }
}

void ArtifactManager::handleReturnAll(const std::string tokens[], int count)
{
    // Expected: RETURN_ALL <researcherName>
    // TODO:
    // 1) Find researcher; error if missing.
    // 2) For each artifact they supervise, clear assignedToName in AVL.
    // 3) Clear researcher's assignment list (removeAllArtifacts()).
    // 4) Print appropriate confirmation message.
    if (count != 2) return;
    ResearcherNode* researcher = researcherTree.findResearcher(tokens[1]);
    if (researcher == nullptr) {
        std::cout << "ERROR: Researcher not found." << std::endl;
    }
    else {
        for (int i = 0; i < researcher->data.numAssigned; i++) {
            artifactTree.clearAssignedTo(researcher->data.assignedArtifacts[i]);
        }
        researcher->data.removeAllArtifacts();
        std::cout << "All artifacts returned by " << tokens[1] << "." << std::endl;
    }
}

void ArtifactManager::handleResearcherLoad(const std::string tokens[], int count)
{
    // Expected: RESEARCHER_LOAD <name>
    // TODO:
    // 1) Find researcher by name.
    // 2) If not found, print error.
    // 3) Otherwise, print number of supervised artifacts in required format.
    if (count != 2) return;
    ResearcherNode* researcher = researcherTree.findResearcher(tokens[1]);
    if (researcher == nullptr) {
        std::cout << "Error: Researcher not found." << std::endl;
    }
    else {
        std::cout << "Researcher " << tokens[1] << " is supervising " << researcher->data.numAssigned << " artifacts." << std::endl;
    }
}

void ArtifactManager::handleMatchRarity(const std::string tokens[], int count)
{
    // Expected: MATCH_RARITY <minRarity>
    // TODO:
    // Traverse AVL tree and print all artifacts with rarity >= minRarity.
    // You may choose any reasonable order (probably inorder) unless specified otherwise
    // in your PDF. Artifacts may be assigned or unassigned; print as required.
    if (count != 2) return;
    std::cout << "=== MATCH_RARITY " << tokens[1] << " ===" << std::endl;
    artifactTree.traversePostOrderForRarity(std::stoi(tokens[1]));

}

void ArtifactManager::handlePrintUnassigned(const std::string tokens[], int count)
{
    // Expected: PRINT_UNASSIGNED
    // TODO:
    // Print a header if needed, then call artifactTree.printUnassigned().
    if (count != 1) return;
    std::cout << "Unassigned artifacts:" << std::endl;
    artifactTree.printUnassigned();
}

void ArtifactManager::handlePrintStats(const std::string tokens[], int count)
{
    // Expected: PRINT_STATS
    // TODO:
    // 1) Compute:
    //    - totalArtifacts (artifactTree.getArtifactCount())
    //    - totalResearchers (researcherTree.getResearcherCount())
    //    - average artifact rarity (floor of totalRarity / totalArtifacts)
    //    - average researcher load (floor of totalLoad / totalResearchers)
    // 2) Print summary lines exactly as in the spec.
    // 3) Then:
    //    - Print researchers using preorder traversal:
    //      researcherTree.traversePreOrderForStats()
    //    - Print artifacts using postorder traversal:
    //      artifactTree.traversePostOrderForStats()
    //    (Exact formatting defined in your PDF.)
    std::cout << "=== SYSTEM STATISTICS ===" << std::endl;
    std::cout << "Artifacts: " << artifactTree.getArtifactCount() << std::endl;
    std::cout << "Researchers: " << researcherTree.getResearcherCount() << std::endl;
    std::cout << "Average rarity: " << artifactTree.getTotalRarity()/artifactTree.getArtifactCount() << std::endl;
    std::cout << "Average load: " << researcherTree.getTotalLoad()/researcherTree.getResearcherCount() << std::endl;
    std::cout << "Researchers:" << std::endl;
    researcherTree.traversePreOrderForStats();
    std::cout << "Artifacts:" << std::endl;
    artifactTree.traversePostOrderForStats();
}

void ArtifactManager::handleClear(const std::string tokens[], int count)
{
    // Expected: CLEAR
    // TODO:
    // Clear both trees and print confirmation message.
    artifactTree.clear();
    researcherTree.clear();
    // e.g. "All data cleared."
    std::cout << "All data cleared." << std::endl;
}
