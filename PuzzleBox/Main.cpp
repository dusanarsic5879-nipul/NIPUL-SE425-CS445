#include <irrlicht.h>
#include <vector>
#include <cmath>

using namespace irr;

const s32 BOARD_COLUMNS = 10;
const s32 BOARD_ROWS = 8;
const f32 CELL_SIZE = 60.0f;

const f32 BOARD_TOP_Y = 0.0f;
const f32 PIECE_SIZE = 55.0f;
const f32 PIECE_Y = BOARD_TOP_Y + PIECE_SIZE * 0.5f;

enum
{
    ID_NOT_PICKABLE = 0,
    ID_PICKABLE = 1 << 0
};

struct Piece
{
    scene::ISceneNode* node = nullptr;
    int quarterTurn = 0;     // Always 0, 1, 2, or 3.
    bool inverted = false;   // Mirror across the local Y axis.
    bool locked = false;     // True once correctly joined.
};

struct Connection
{
    int from;
    int to;

    // Position of "to" relative to "from" in the unrotated original model.
    core::vector3df localOffset;
};

class InputReceiver : public IEventReceiver
{
public:
    bool leftDown = false;
    bool leftPressed = false;
    bool leftReleased = false;
    core::position2di mousePosition;

    InputReceiver()
    {
        for (u32 i = 0; i < KEY_KEY_CODES_COUNT; ++i)
            keyPressed[i] = false;
    }

    bool OnEvent(const SEvent& event) override
    {
        if (event.EventType == EET_MOUSE_INPUT_EVENT)
        {
            mousePosition = core::position2di(
                event.MouseInput.X,
                event.MouseInput.Y);

            if (event.MouseInput.Event == EMIE_LMOUSE_PRESSED_DOWN)
            {
                leftDown = true;
                leftPressed = true;
            }

            if (event.MouseInput.Event == EMIE_LMOUSE_LEFT_UP)
            {
                leftDown = false;
                leftReleased = true;
            }
        }

        if (event.EventType == EET_KEY_INPUT_EVENT &&
            event.KeyInput.PressedDown)
        {
            keyPressed[event.KeyInput.Key] = true;
        }

        return false;
    }

    bool consumeKey(EKEY_CODE key)
    {
        bool result = keyPressed[key];
        keyPressed[key] = false;
        return result;
    }

    bool consumeLeftPressed()
    {
        bool result = leftPressed;
        leftPressed = false;
        return result;
    }

    bool consumeLeftReleased()
    {
        bool result = leftReleased;
        leftReleased = false;
        return result;
    }

private:
    bool keyPressed[KEY_KEY_CODES_COUNT];
};

void setUnlitMeshColor(
    scene::ISceneManager* smgr,
    scene::IMeshSceneNode* node,
    const video::SColor& color)
{
    node->setMaterialFlag(video::EMF_LIGHTING, false);

    // Cube meshes start with white vertex colours.
    // This changes the actual rendered vertex colour.
    smgr->getMeshManipulator()->setVertexColors(node->getMesh(), color);

    video::SMaterial& material = node->getMaterial(0);
    material.Lighting = false;
    material.AmbientColor = color;
    material.DiffuseColor = color;
    material.EmissiveColor = video::SColor(0, 0, 0, 0);
}

void createCheckerBoard(scene::ISceneManager* smgr)
{
    const f32 firstX = -((BOARD_COLUMNS - 1) * CELL_SIZE) * 0.5f;
    const f32 firstZ = -((BOARD_ROWS - 1) * CELL_SIZE) * 0.5f;

    for (s32 row = 0; row < BOARD_ROWS; ++row)
    {
        for (s32 column = 0; column < BOARD_COLUMNS; ++column)
        {
            const bool darkSquare = ((row + column) % 2) == 0;

            scene::IMeshSceneNode* square = smgr->addCubeSceneNode(
                1.0f,
                nullptr,
                ID_NOT_PICKABLE,
                core::vector3df(
                    firstX + column * CELL_SIZE,
                    -2.0f,
                    firstZ + row * CELL_SIZE),
                core::vector3df(0, 0, 0),
                core::vector3df(CELL_SIZE * 0.97f, 4.0f, CELL_SIZE * 0.97f));

            const video::SColor squareColor = darkSquare
                ? video::SColor(255, 75, 42, 20)      // dark brown
                : video::SColor(255, 181, 122, 67);   // light brown

            setUnlitMeshColor(smgr, square, squareColor);
        }
    }
}

class PuzzleGame
{
public:
    PuzzleGame(scene::ISceneManager* sceneManager,
        scene::ISceneCollisionManager* collisionManager,
        InputReceiver& inputReceiver)
        : smgr(sceneManager),
        collision(collisionManager),
        input(inputReceiver),
        boardPlane(core::vector3df(0, 0, 0),
            core::vector3df(0, 1, 0))
    {
    }
    bool cellToWorld(s32 column, s32 row, core::vector3df& position) const
    {
        if (column < 0 || column >= BOARD_COLUMNS ||
            row < 0 || row >= BOARD_ROWS)
        {
            return false;
        }

        const f32 firstX = -((BOARD_COLUMNS - 1) * CELL_SIZE) * 0.5f;
        const f32 firstZ = -((BOARD_ROWS - 1) * CELL_SIZE) * 0.5f;

        position = core::vector3df(
            firstX + column * CELL_SIZE,
            PIECE_Y,
            firstZ + row * CELL_SIZE);

        return true;
    }

    bool worldToCell(const core::vector3df& position, s32& column, s32& row) const
    {
        const f32 firstX = -((BOARD_COLUMNS - 1) * CELL_SIZE) * 0.5f;
        const f32 firstZ = -((BOARD_ROWS - 1) * CELL_SIZE) * 0.5f;

        column = static_cast<s32>(
            std::round((position.X - firstX) / CELL_SIZE));

        row = static_cast<s32>(
            std::round((position.Z - firstZ) / CELL_SIZE));

        return column >= 0 && column < BOARD_COLUMNS &&
            row >= 0 && row < BOARD_ROWS;
    }

    bool isCellOccupied(s32 column, s32 row, const Piece* ignoredPiece) const
    {
        for (const Piece& piece : pieces)
        {
            if (&piece == ignoredPiece)
                continue;

            s32 otherColumn;
            s32 otherRow;

            if (worldToCell(piece.node->getPosition(), otherColumn, otherRow) &&
                otherColumn == column && otherRow == row)
            {
                return true;
            }
        }

        return false;
    }

    bool isValidEmptyBoardPosition(
        const core::vector3df& position,
        const Piece* ignoredPiece) const
    {
        s32 column;
        s32 row;

        return worldToCell(position, column, row) &&
            !isCellOccupied(column, row, ignoredPiece);
    }

    void createDemoPieces()
    {
        addPiece(1, 1, video::SColor(255, 220, 90, 90));
        addPiece(7, 1, video::SColor(255, 90, 220, 120));
        addPiece(2, 6, video::SColor(255, 80, 130, 230));
        addPiece(8, 5, video::SColor(255, 230, 210, 80));

        connections.push_back({ 0, 1, core::vector3df(CELL_SIZE, 0, 0) });
        connections.push_back({ 0, 2, core::vector3df(0, 0, CELL_SIZE) });
        connections.push_back({ 1, 3, core::vector3df(0, 0, CELL_SIZE) });
        connections.push_back({ 2, 3, core::vector3df(CELL_SIZE, 0, 0) });
    }

    void update()
    {
        if (input.consumeLeftPressed())
            beginDrag();

        if (selected != nullptr && !selected->locked)
        {
            if (input.consumeKey(KEY_KEY_Q))
                rotateSelected(-1); // Q = rotate left

            if (input.consumeKey(KEY_KEY_E))
                rotateSelected(1);  // E = rotate right

            if (input.consumeKey(KEY_KEY_F))
                flipSelected();     // F = invert/mirror
        }

        if (dragging && selected != nullptr && input.leftDown)
            dragSelectedToMouse();

        const bool mouseReleased = input.consumeLeftReleased();

        if (dragging && mouseReleased)
        {
            const core::vector3df positionBeforeSnap =
                selected->node->getPosition();

            trySnapSelectedPiece();

            if (!selected->locked &&
                !isValidEmptyBoardPosition(positionBeforeSnap, selected))
            {
                selected->node->setPosition(dragStartPosition);
            }

            dragging = false;
        }
    }

private:
    scene::ISceneManager* smgr;
    scene::ISceneCollisionManager* collision;
    InputReceiver& input;
    core::plane3df boardPlane;

    std::vector<Piece> pieces;
    std::vector<Connection> connections;

    Piece* selected = nullptr;
    bool dragging = false;
    core::vector3df dragOffset;
    core::vector3df dragStartPosition;

    void addPiece(s32 column, s32 row, const video::SColor& color)
    {
        core::vector3df position;
        cellToWorld(column, row, position);

        scene::IMeshSceneNode* node = smgr->addCubeSceneNode(
            PIECE_SIZE,
            nullptr,
            ID_PICKABLE,
            position);

        setUnlitMeshColor(smgr, node, color);

		node->setDebugDataVisible(scene::EDS_BBOX);// Show bounding box for easier picking. debug only.

        Piece piece;
        piece.node = node;
        pieces.push_back(piece);
    }

    Piece* findPiece(scene::ISceneNode* node)
    {
        for (Piece& piece : pieces)
        {
            if (piece.node == node)
                return &piece;
        }

        return nullptr;
    }

    Piece* pickPiece()
    {
        const core::line3df ray =
            collision->getRayFromScreenCoordinates(input.mousePosition);

        scene::ISceneNode* node =
            collision->getSceneNodeFromRayBB(
                ray,
                ID_PICKABLE,
                true); // Ignore debug-only nodes.

        return findPiece(node);
    }

    bool mouseOnBoard(core::vector3df& position)
    {
        const core::line3df ray =
            collision->getRayFromScreenCoordinates(input.mousePosition);

        return boardPlane.getIntersectionWithLine(
            ray.start,
            ray.getVector(),
            position);
    }

    void beginDrag()
    {
        Piece* picked = pickPiece();

        if (picked == nullptr || picked->locked)
        {
            selected = nullptr;
            dragging = false;
            return;
        }

        selected = picked;
        dragging = true;
        dragStartPosition = selected->node->getPosition();

        core::vector3df boardPosition;
        if (mouseOnBoard(boardPosition))
            dragOffset = selected->node->getPosition() - boardPosition;
    }

    void dragSelectedToMouse()
    {
        core::vector3df boardPosition;
        if (!mouseOnBoard(boardPosition))
            return;

        boardPosition += dragOffset;

        s32 column;
        s32 row;

        if (!worldToCell(boardPosition, column, row))
            return;

        if (isCellOccupied(column, row, selected))
            return;

        core::vector3df cellPosition;
        cellToWorld(column, row, cellPosition);

        selected->node->setPosition(cellPosition);
    }

    void rotateSelected(int direction)
    {
        selected->quarterTurn =
            (selected->quarterTurn + direction + 4) % 4;

        applyTransform(*selected);
    }

    void flipSelected()
    {
        selected->inverted = !selected->inverted;
        applyTransform(*selected);
    }

    void applyTransform(Piece& piece)
    {
        piece.node->setRotation(
            core::vector3df(0, piece.quarterTurn * 90.0f, 0));

        piece.node->setScale(
            core::vector3df(piece.inverted ? -1.0f : 1.0f, 1.0f, 1.0f));

        piece.node->updateAbsolutePosition();
    }

    bool getOriginalOffset(int from, int to, core::vector3df& offset)
    {
        for (const Connection& connection : connections)
        {
            if (connection.from == from && connection.to == to)
            {
                offset = connection.localOffset;
                return true;
            }

            if (connection.from == to && connection.to == from)
            {
                offset = -connection.localOffset;
                return true;
            }
        }

        return false;
    }

    core::vector3df transformLocalOffset(
        core::vector3df offset,
        const Piece& piece)
    {
        // Apply the same local mirror used by the visual node.
        if (piece.inverted)
            offset.X = -offset.X;

        // Apply exactly one of four legal Y rotations.
        core::matrix4 rotation;
        rotation.setRotationDegrees(
            core::vector3df(0, piece.quarterTurn * 90.0f, 0));
        rotation.rotateVect(offset);

        return offset;
    }

    int indexOf(const Piece* piece) const
    {
        for (u32 i = 0; i < pieces.size(); ++i)
        {
            if (&pieces[i] == piece)
                return static_cast<int>(i);
        }

        return -1;
    }

    void trySnapSelectedPiece()
    {
        const int selectedIndex = indexOf(selected);
        if (selectedIndex < 0)
            return;

        for (u32 otherIndex = 0; otherIndex < pieces.size(); ++otherIndex)
        {
            if (static_cast<int>(otherIndex) == selectedIndex)
                continue;

            Piece& other = pieces[otherIndex];
            core::vector3df originalOffset;

            // Rule 1: only originally adjacent pieces may connect.
            if (!getOriginalOffset(
                selectedIndex,
                static_cast<int>(otherIndex),
                originalOffset))
            {
                continue;
            }

            // Rule 2: their LOCAL orientations must be identical.
            if (selected->quarterTurn != other.quarterTurn ||
                selected->inverted != other.inverted)
            {
                continue;
            }

            // Rule 3: calculate where selected must be beside other,
            // using selected's local orientation.
            const core::vector3df transformedOffset =
                transformLocalOffset(originalOffset, *selected);

            core::vector3df snapPosition =
                other.node->getPosition() - transformedOffset;
            snapPosition.Y = selected->node->getPosition().Y;

            const f32 snapDistance = 22.0f;

            if (selected->node->getPosition().getDistanceFrom(snapPosition)
                <= CELL_SIZE * 0.75f &&
                isValidEmptyBoardPosition(snapPosition, selected))
            {
                selected->node->setPosition(snapPosition);
                selected->locked = true;
                other.locked = true;
                return;
            }
        }
    }
};

int main()
{
    InputReceiver receiver;

    IrrlichtDevice* device = createDevice(
        video::EDT_DIRECT3D9,
        core::dimension2d<u32>(1270, 720),
        16,
        false,
        false,
        true,
        &receiver);

    if (device == nullptr)
        return 1;

    device->setWindowCaption(
        L"PuzzleBox prototype - Q/E rotate, F flip, drag with mouse");

    video::IVideoDriver* driver = device->getVideoDriver();
    scene::ISceneManager* smgr = device->getSceneManager();

    smgr->setAmbientLight(video::SColorf(0.75f, 0.75f, 0.75f, 1.0f));
	createCheckerBoard(smgr);
    
    scene::ICameraSceneNode* camera = smgr->addCameraSceneNode(
        nullptr,
        core::vector3df(280.0f, 320.0f, -460.0f), // right, high, toward viewer
        core::vector3df(0.0f, 0.0f, 0.0f));       // centre of board

    camera->setFOV(core::PI / 3.2f);

    PuzzleGame game(
        smgr,
        smgr->getSceneCollisionManager(),
        receiver);

    game.createDemoPieces();

    while (device->run())
    {
        if (!device->isWindowActive())
            continue;

        game.update();

        driver->beginScene(
            true,
            true,
            video::SColor(255, 35, 45, 60));

        smgr->drawAll();
        device->getGUIEnvironment()->drawAll();
        driver->endScene();
    }

    device->drop();
    return 0;
}