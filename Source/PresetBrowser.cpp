#include "PresetBrowser.h"
#include "Theme.h"
#include <iostream>

PresetBrowser::PresetBrowser(const juce::File& root, const juce::KnownPluginList& pluginList)
    : rootFolder(root), currentFolder(root), knownPlugins(pluginList)
{
    setVisible(true);
    setWantsKeyboardFocus(false);

    folderSelector.onChange = [this]()
    {
        int idx = folderSelector.getSelectedItemIndex();
        if (idx >= 0 && idx < folderPaths.size())
        {
            currentFolder = folderPaths[idx];
            scanFolder();
        }
    };
    addAndMakeVisible(folderSelector);

    presetList.setModel(this);
    presetList.setColour(juce::ListBox::backgroundColourId, Theme::panel());
    presetList.setColour(juce::ListBox::outlineColourId, Theme::line());
    presetList.setRowHeight(24);
    presetList.setMouseClickGrabsKeyboardFocus(true);
    presetList.setWantsKeyboardFocus(true);
    addAndMakeVisible(presetList);

    std::cerr << "[PresetBrowser] ListBox created and configured" << std::endl;

    initButton.addListener(this);
    initButton.setColour(juce::TextButton::buttonColourId, Theme::panelHi());
    addAndMakeVisible(initButton);

    loadButton.addListener(this);
    loadButton.setColour(juce::TextButton::buttonColourId, Theme::green());
    addAndMakeVisible(loadButton);

    deleteButton.addListener(this);
    deleteButton.setColour(juce::TextButton::buttonColourId, Theme::red());
    addAndMakeVisible(deleteButton);

    saveButton.addListener(this);
    saveButton.setColour(juce::TextButton::buttonColourId, Theme::blue());
    addAndMakeVisible(saveButton);

    newFolderButton.addListener(this);
    newFolderButton.setColour(juce::TextButton::buttonColourId, Theme::panelHi());
    addAndMakeVisible(newFolderButton);

    openFolderButton.addListener(this);
    openFolderButton.setColour(juce::TextButton::buttonColourId, Theme::panelHi());
    addAndMakeVisible(openFolderButton);

    presetNameEditor.setTextToShowWhenEmpty("Preset name...", Theme::dim());
    presetNameEditor.setColour(juce::TextEditor::backgroundColourId, Theme::panel());
    presetNameEditor.setColour(juce::TextEditor::outlineColourId, Theme::line());
    presetNameEditor.setColour(juce::TextEditor::textColourId, Theme::text());
    presetNameEditor.setColour(juce::TextEditor::highlightColourId, Theme::blue());
    presetNameEditor.setColour(juce::TextEditor::focusedOutlineColourId, Theme::amber());
    presetNameEditor.setColour(juce::CaretComponent::caretColourId, Theme::text());
    presetNameEditor.setMultiLine(false);
    presetNameEditor.setReturnKeyStartsNewLine(false);
    presetNameEditor.setSelectAllWhenFocused(true);
    presetNameEditor.setWantsKeyboardFocus(true);
    presetNameEditor.setInputRestrictions(100);
    addAndMakeVisible(presetNameEditor);

    // Notes section - display only, use button to edit via popup
    notesLabel.setText("Notes:", juce::dontSendNotification);
    notesLabel.setColour(juce::Label::textColourId, Theme::dim());
    addAndMakeVisible(notesLabel);

    editNotesButton.addListener(this);
    editNotesButton.setColour(juce::TextButton::buttonColourId, Theme::panelHi());
    addAndMakeVisible(editNotesButton);

    notesEditor.setTextToShowWhenEmpty("Select a preset to add notes...", Theme::dim());
    notesEditor.setColour(juce::TextEditor::backgroundColourId, Theme::panel());
    notesEditor.setColour(juce::TextEditor::outlineColourId, Theme::line());
    notesEditor.setColour(juce::TextEditor::textColourId, Theme::text());
    notesEditor.setReadOnly(true);
    notesEditor.setMultiLine(true);
    addAndMakeVisible(notesEditor);

    // Plugins display section
    pluginsLabel.setText("Plugins:", juce::dontSendNotification);
    pluginsLabel.setColour(juce::Label::textColourId, Theme::dim());
    addAndMakeVisible(pluginsLabel);

    pluginsDisplay.setTextToShowWhenEmpty("No preset selected", Theme::dim());
    pluginsDisplay.setColour(juce::TextEditor::backgroundColourId, Theme::panel());
    pluginsDisplay.setColour(juce::TextEditor::outlineColourId, Theme::line());
    pluginsDisplay.setColour(juce::TextEditor::textColourId, Theme::text());
    pluginsDisplay.setReadOnly(true);
    pluginsDisplay.setMultiLine(true);
    pluginsDisplay.setFont(juce::Font(11.0f));
    addAndMakeVisible(pluginsDisplay);

    refresh();
}

PresetBrowser::~PresetBrowser()
{
    initButton.removeListener(this);
    loadButton.removeListener(this);
    deleteButton.removeListener(this);
    saveButton.removeListener(this);
    newFolderButton.removeListener(this);
    openFolderButton.removeListener(this);
    editNotesButton.removeListener(this);
}

void PresetBrowser::setRootFolder(const juce::File& folder)
{
    rootFolder = folder;
    currentFolder = folder;
    refresh();
}

void PresetBrowser::refresh()
{
    // Build folder list
    folderNames.clear();
    folderPaths.clear();

    folderNames.add("/ (Root)");
    folderPaths.add(rootFolder);

    scanSubfolders(rootFolder, folderNames, "");

    folderSelector.clear();
    int id = 1;
    for (const auto& name : folderNames)
        folderSelector.addItem(name, id++);

    // Select current folder
    int idx = folderPaths.indexOf(currentFolder);
    if (idx >= 0)
        folderSelector.setSelectedItemIndex(idx, juce::dontSendNotification);
    else
        folderSelector.setSelectedItemIndex(0, juce::dontSendNotification);

    scanFolder();
}

void PresetBrowser::scanSubfolders(const juce::File& folder, juce::StringArray& folders, const juce::String& prefix)
{
    for (const auto& child : folder.findChildFiles(juce::File::findDirectories, false))
    {
        juce::String displayName = prefix + "  " + child.getFileName();
        folders.add(displayName);
        folderPaths.add(child);
        scanSubfolders(child, folders, prefix + "  ");
    }
}

void PresetBrowser::scanFolder()
{
    presetFiles.clear();

    std::cerr << "[PresetBrowser] Scanning folder: " << currentFolder.getFullPathName() << std::endl;

    if (currentFolder.exists())
    {
        for (const auto& file : currentFolder.findChildFiles(juce::File::findFiles, false, "*.uhbikchain"))
        {
            presetFiles.add(file);
            std::cerr << "[PresetBrowser] Found preset: " << file.getFileName() << std::endl;
        }
    }

    std::cerr << "[PresetBrowser] Total presets found: " << presetFiles.size() << std::endl;

    cachePresetAvailability();
    presetList.updateContent();
    presetList.repaint();
}

bool PresetBrowser::checkPluginsAvailable(const juce::String& pluginsString)
{
    if (pluginsString.isEmpty())
        return true;

    // Parse comma-separated plugin names
    juce::StringArray pluginNames;
    pluginNames.addTokens(pluginsString, ",", "");

    for (auto& name : pluginNames)
    {
        name = name.trim();
        if (name.isEmpty())
            continue;

        // Check if this plugin exists in known plugins
        bool found = false;
        for (const auto& desc : knownPlugins.getTypes())
        {
            if (desc.name.containsIgnoreCase(name) || name.containsIgnoreCase(desc.name))
            {
                found = true;
                break;
            }
        }

        if (!found)
        {
            std::cerr << "[PresetBrowser] Plugin not found: " << name << std::endl;
            return false;
        }
    }

    return true;
}

void PresetBrowser::cachePresetAvailability()
{
    presetAvailability.clear();
    presetAvailability.resize(static_cast<size_t>(presetFiles.size()), true);

    for (int i = 0; i < presetFiles.size(); ++i)
    {
        auto xml = juce::XmlDocument::parse(presetFiles[i]);
        if (xml != nullptr)
        {
            juce::String plugins = xml->getStringAttribute("plugins", "");
            presetAvailability[static_cast<size_t>(i)] = checkPluginsAvailable(plugins);
        }
    }
}

void PresetBrowser::paint(juce::Graphics& g)
{
    g.fillAll(Theme::bg());

    // Header
    g.setColour(Theme::panel());
    g.fillRect(0, 0, getWidth(), 30);

    g.setColour(Theme::text());
    g.setFont(14.0f);
    g.drawText("PRESETS", 10, 0, 100, 30, juce::Justification::centredLeft);
}

void PresetBrowser::resized()
{
    auto bounds = getLocalBounds();

    // Header
    bounds.removeFromTop(30);

    // Folder selector row with open button
    auto folderArea = bounds.removeFromTop(28);
    openFolderButton.setBounds(folderArea.removeFromRight(50).reduced(2, 2));
    folderSelector.setBounds(folderArea.reduced(4, 2));

    // Init/Load/Delete button row
    auto loadArea = bounds.removeFromBottom(32);
    auto loadBounds = loadArea.reduced(4, 2);
    int buttonWidth = loadBounds.getWidth() / 3 - 3;
    initButton.setBounds(loadBounds.removeFromLeft(buttonWidth));
    loadBounds.removeFromLeft(4);
    loadButton.setBounds(loadBounds.removeFromLeft(buttonWidth));
    loadBounds.removeFromLeft(4);
    deleteButton.setBounds(loadBounds);

    // Save area at bottom
    auto saveArea = bounds.removeFromBottom(60);
    presetNameEditor.setBounds(saveArea.removeFromTop(28).reduced(4, 2));
    auto buttonArea = saveArea.reduced(4, 2);
    saveButton.setBounds(buttonArea.removeFromLeft(buttonArea.getWidth() / 2 - 2));
    buttonArea.removeFromLeft(4);
    newFolderButton.setBounds(buttonArea);

    // Plugins area at bottom (above save)
    auto pluginsArea = bounds.removeFromBottom(60);
    auto pluginsHeader = pluginsArea.removeFromTop(18);
    pluginsLabel.setBounds(pluginsHeader.reduced(4, 0));
    pluginsDisplay.setBounds(pluginsArea.reduced(4, 2));

    // Notes area at bottom (above plugins)
    auto notesArea = bounds.removeFromBottom(80);
    auto notesHeader = notesArea.removeFromTop(18);
    notesLabel.setBounds(notesHeader.removeFromLeft(50).reduced(4, 0));
    editNotesButton.setBounds(notesHeader.removeFromRight(40).reduced(2, 0));
    notesEditor.setBounds(notesArea.reduced(4, 2));

    // Preset list
    presetList.setBounds(bounds.reduced(4));
}

int PresetBrowser::getNumRows()
{
    return presetFiles.size();
}

void PresetBrowser::paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected)
{
    if (rowNumber < 0 || rowNumber >= presetFiles.size())
        return;

    if (rowIsSelected)
        g.fillAll(Theme::panelHi());

    // Check if all plugins are available for this preset
    bool available = true;
    if (static_cast<size_t>(rowNumber) < presetAvailability.size())
        available = presetAvailability[static_cast<size_t>(rowNumber)];

    // Use orange/dimmed for unavailable presets, white for available
    if (available)
        g.setColour(Theme::text());
    else
        g.setColour(juce::Colour(0xffaa6633));  // Orange-brown for missing plugins

    g.setFont(13.0f);

    auto presetName = presetFiles[rowNumber].getFileNameWithoutExtension();

    // Add warning icon for unavailable presets
    if (!available)
        presetName = juce::String(juce::CharPointer_UTF8("\xe2\x9a\xa0 ")) + presetName;  // ⚠ warning symbol

    g.drawText(presetName, 8, 0, width - 16, height, juce::Justification::centredLeft);
}

void PresetBrowser::listBoxItemClicked(int row, const juce::MouseEvent&)
{
    std::cerr << "[PresetBrowser] List item clicked: row=" << row << ", presetFiles.size()=" << presetFiles.size() << std::endl;

    if (row >= 0 && row < presetFiles.size())
    {
        // Save notes for previously selected preset
        if (selectedPreset.exists())
            saveNotesForPreset(selectedPreset);

        selectedPreset = presetFiles[row];
        presetNameEditor.setText(presetFiles[row].getFileNameWithoutExtension());
        loadNotesForPreset(selectedPreset);
        loadMetadataForPreset(selectedPreset);
        std::cerr << "[PresetBrowser] Selected preset: " << selectedPreset.getFileName() << std::endl;
    }
}

void PresetBrowser::listBoxItemDoubleClicked(int row, const juce::MouseEvent&)
{
    std::cerr << "[PresetBrowser] List item DOUBLE clicked: row=" << row << std::endl;

    if (row >= 0 && row < presetFiles.size() && listener != nullptr)
    {
        std::cerr << "[PresetBrowser] Loading preset: " << presetFiles[row].getFileName() << std::endl;
        listener->presetSelected(presetFiles[row]);
    }
}

void PresetBrowser::selectedRowsChanged(int lastRowSelected)
{
    std::cerr << "[PresetBrowser] selectedRowsChanged: row=" << lastRowSelected << std::endl;

    if (lastRowSelected >= 0 && lastRowSelected < presetFiles.size())
    {
        // Save notes for previously selected preset
        if (selectedPreset.exists())
            saveNotesForPreset(selectedPreset);

        selectedPreset = presetFiles[lastRowSelected];
        presetNameEditor.setText(presetFiles[lastRowSelected].getFileNameWithoutExtension());
        loadNotesForPreset(selectedPreset);
        loadMetadataForPreset(selectedPreset);
        std::cerr << "[PresetBrowser] Selected preset via row change: " << selectedPreset.getFileName() << std::endl;
    }
}

void PresetBrowser::buttonClicked(juce::Button* button)
{
    if (button == &initButton)
    {
        if (listener != nullptr)
        {
            listener->initPresetRequested();
            // Clear selection state
            selectedPreset = juce::File();
            presetNameEditor.clear();
            notesEditor.clear();
            pluginsDisplay.setText("Empty chain");
            presetList.deselectAllRows();
        }
    }
    else if (button == &loadButton)
    {
        std::cerr << "[PresetBrowser] Load button clicked, selectedPreset: " << selectedPreset.getFullPathName() << std::endl;
        if (selectedPreset.exists() && listener != nullptr)
        {
            std::cerr << "[PresetBrowser] Loading preset via button: " << selectedPreset.getFileName() << std::endl;
            listener->presetSelected(selectedPreset);
        }
    }
    else if (button == &deleteButton)
    {
        if (selectedPreset.exists())
        {
            // Delete preset with confirmation
            auto* alertWindow = new juce::AlertWindow("Delete Preset",
                "Are you sure you want to delete \"" + selectedPreset.getFileNameWithoutExtension() + "\"?",
                juce::MessageBoxIconType::WarningIcon);
            alertWindow->addButton("Delete", 1);
            alertWindow->addButton("Cancel", 0, juce::KeyPress(juce::KeyPress::escapeKey));

            alertWindow->enterModalState(true, juce::ModalCallbackFunction::create(
                [this, alertWindow](int result)
                {
                    if (result == 1)
                    {
                        // Delete the preset file
                        if (selectedPreset.deleteFile())
                        {
                            // Also delete notes file if it exists
                            getNotesFile(selectedPreset).deleteFile();
                            std::cerr << "[PresetBrowser] Deleted preset: " << selectedPreset.getFileName() << std::endl;
                            selectedPreset = juce::File();
                            refresh();
                        }
                    }
                    delete alertWindow;
                }), true);
        }
        else if (currentFolder.exists() && currentFolder != rootFolder)
        {
            // Delete current folder with confirmation
            auto* alertWindow = new juce::AlertWindow("Delete Folder",
                "Are you sure you want to delete folder \"" + currentFolder.getFileName() + "\" and all its contents?",
                juce::MessageBoxIconType::WarningIcon);
            alertWindow->addButton("Delete", 1);
            alertWindow->addButton("Cancel", 0, juce::KeyPress(juce::KeyPress::escapeKey));

            alertWindow->enterModalState(true, juce::ModalCallbackFunction::create(
                [this, alertWindow](int result)
                {
                    if (result == 1)
                    {
                        juce::File folderToDelete = currentFolder;
                        currentFolder = rootFolder;
                        if (folderToDelete.deleteRecursively())
                        {
                            std::cerr << "[PresetBrowser] Deleted folder: " << folderToDelete.getFileName() << std::endl;
                            refresh();
                        }
                    }
                    delete alertWindow;
                }), true);
        }
    }
    else if (button == &openFolderButton)
    {
        // Open current folder in file manager
        if (currentFolder.exists())
        {
            currentFolder.revealToUser();
        }
    }
    else if (button == &editNotesButton)
    {
        if (selectedPreset.exists())
            showNotesEditor();
    }
    else if (button == &saveButton)
    {
        // Load existing metadata if a preset is selected
        juce::String currentName = presetNameEditor.getText();
        juce::String currentAuthor, currentTags, currentNotes;

        if (selectedPreset.exists())
        {
            auto xmlDoc = juce::XmlDocument::parse(selectedPreset);
            if (xmlDoc != nullptr && xmlDoc->hasTagName("UhbikChainPreset"))
            {
                if (currentName.isEmpty())
                    currentName = selectedPreset.getFileNameWithoutExtension();
                currentAuthor = xmlDoc->getStringAttribute("author", "");
                currentTags = xmlDoc->getStringAttribute("tags", "");
                currentNotes = xmlDoc->getStringAttribute("notes", "");
            }
        }

        // Use popup dialog with all metadata fields (pre-populated)
        auto* alertWindow = new juce::AlertWindow("Save Preset", "", juce::MessageBoxIconType::NoIcon);
        alertWindow->addTextEditor("name", currentName, "Name:");
        alertWindow->addTextEditor("author", currentAuthor, "Author:");
        alertWindow->addTextEditor("tags", currentTags, "Tags (comma separated):");
        alertWindow->addTextEditor("notes", currentNotes, "Notes:");

        // Make notes field multiline
        if (auto* te = alertWindow->getTextEditor("notes"))
        {
            te->setMultiLine(true);
            te->setReturnKeyStartsNewLine(true);
        }

        alertWindow->addButton("Save", 1);
        alertWindow->addButton("Cancel", 0, juce::KeyPress(juce::KeyPress::escapeKey));

        // Give focus to the name editor
        if (auto* te = alertWindow->getTextEditor("name"))
            te->grabKeyboardFocus();

        alertWindow->enterModalState(true, juce::ModalCallbackFunction::create(
            [this, alertWindow](int result)
            {
                if (result == 1)
                {
                    auto name = alertWindow->getTextEditorContents("name").trim();
                    auto author = alertWindow->getTextEditorContents("author").trim();
                    auto tags = alertWindow->getTextEditorContents("tags").trim();
                    auto notes = alertWindow->getTextEditorContents("notes");

                    if (name.isNotEmpty() && listener != nullptr)
                    {
                        listener->savePresetRequested(currentFolder, name, author, tags, notes);
                        presetNameEditor.clear();
                        refresh();
                    }
                }
                delete alertWindow;
            }), true);
    }
    else if (button == &newFolderButton)
    {
        auto* alertWindow = new juce::AlertWindow("New Folder", "Enter folder name:", juce::MessageBoxIconType::NoIcon);
        alertWindow->addTextEditor("name", "", "Name:");
        alertWindow->addButton("Create", 1, juce::KeyPress(juce::KeyPress::returnKey));
        alertWindow->addButton("Cancel", 0, juce::KeyPress(juce::KeyPress::escapeKey));

        if (auto* te = alertWindow->getTextEditor("name"))
            te->grabKeyboardFocus();

        alertWindow->enterModalState(true, juce::ModalCallbackFunction::create(
            [this, alertWindow](int result)
            {
                if (result == 1)
                {
                    auto folderName = alertWindow->getTextEditorContents("name").trim();
                    if (folderName.isNotEmpty())
                    {
                        auto newFolder = currentFolder.getChildFile(folderName);
                        if (newFolder.createDirectory())
                        {
                            refresh();
                            int idx = folderPaths.indexOf(newFolder);
                            if (idx >= 0)
                                folderSelector.setSelectedItemIndex(idx);
                        }
                    }
                }
                delete alertWindow;
            }), true);
    }
}

juce::File PresetBrowser::getNotesFile(const juce::File& presetFile)
{
    return presetFile.withFileExtension(".notes");
}

void PresetBrowser::loadNotesForPreset(const juce::File& presetFile)
{
    auto notesFile = getNotesFile(presetFile);
    if (notesFile.existsAsFile())
    {
        notesEditor.setText(notesFile.loadFileAsString());
    }
    else
    {
        notesEditor.clear();
    }
}

void PresetBrowser::loadMetadataForPreset(const juce::File& presetFile)
{
    // Try to parse as XML preset format
    auto xmlDoc = juce::XmlDocument::parse(presetFile);
    if (xmlDoc != nullptr && xmlDoc->hasTagName("UhbikChainPreset"))
    {
        juce::String plugins = xmlDoc->getStringAttribute("plugins", "");
        int pluginCount = xmlDoc->getIntAttribute("pluginCount", 0);
        juce::String author = xmlDoc->getStringAttribute("author", "");
        juce::String tags = xmlDoc->getStringAttribute("tags", "");
        juce::String notes = xmlDoc->getStringAttribute("notes", "");

        juce::String displayText;
        if (pluginCount > 0)
        {
            displayText = juce::String(pluginCount) + " effect(s):\n" + plugins.replace(", ", "\n");
        }
        else
        {
            displayText = "Empty chain";
        }

        if (author.isNotEmpty())
            displayText += "\n\nAuthor: " + author;
        if (tags.isNotEmpty())
            displayText += "\nTags: " + tags;

        pluginsDisplay.setText(displayText);

        // Show notes from XML (not separate file)
        notesEditor.setText(notes);
    }
    else
    {
        // Legacy format - try separate notes file
        pluginsDisplay.setText("(Legacy preset format)");
        loadNotesForPreset(presetFile);
    }
}

void PresetBrowser::saveNotesForPreset(const juce::File& presetFile)
{
    auto notesFile = getNotesFile(presetFile);
    auto text = notesEditor.getText();

    if (text.isEmpty())
    {
        notesFile.deleteFile();
    }
    else
    {
        notesFile.replaceWithText(text);
    }
}

void PresetBrowser::showNotesEditor()
{
    if (!selectedPreset.exists())
        return;

    // Load current metadata from XML
    juce::String currentName = selectedPreset.getFileNameWithoutExtension();
    juce::String currentAuthor, currentTags, currentNotes;

    auto xmlDoc = juce::XmlDocument::parse(selectedPreset);
    if (xmlDoc != nullptr && xmlDoc->hasTagName("UhbikChainPreset"))
    {
        currentAuthor = xmlDoc->getStringAttribute("author", "");
        currentTags = xmlDoc->getStringAttribute("tags", "");
        currentNotes = xmlDoc->getStringAttribute("notes", "");
    }

    auto* alertWindow = new juce::AlertWindow("Edit Preset", "", juce::MessageBoxIconType::NoIcon);
    alertWindow->addTextEditor("name", currentName, "Name:");
    alertWindow->addTextEditor("author", currentAuthor, "Author:");
    alertWindow->addTextEditor("tags", currentTags, "Tags (comma separated):");
    alertWindow->addTextEditor("notes", currentNotes, "Notes:");

    // Make notes field multiline
    if (auto* te = alertWindow->getTextEditor("notes"))
    {
        te->setMultiLine(true);
        te->setReturnKeyStartsNewLine(true);
    }

    alertWindow->addButton("Save", 1);
    alertWindow->addButton("Cancel", 0, juce::KeyPress(juce::KeyPress::escapeKey));

    // Give focus to the name editor
    if (auto* te = alertWindow->getTextEditor("name"))
        te->grabKeyboardFocus();

    alertWindow->enterModalState(true, juce::ModalCallbackFunction::create(
        [this, alertWindow, xmlDoc = std::move(xmlDoc)](int result) mutable
        {
            if (result == 1 && xmlDoc != nullptr)
            {
                auto newName = alertWindow->getTextEditorContents("name").trim();
                auto author = alertWindow->getTextEditorContents("author").trim();
                auto tags = alertWindow->getTextEditorContents("tags").trim();
                auto notes = alertWindow->getTextEditorContents("notes");

                // Update XML attributes
                xmlDoc->setAttribute("name", newName);
                xmlDoc->setAttribute("author", author);
                xmlDoc->setAttribute("tags", tags);
                xmlDoc->setAttribute("notes", notes);

                // Handle rename if name changed
                juce::String oldName = selectedPreset.getFileNameWithoutExtension();
                if (newName != oldName && newName.isNotEmpty())
                {
                    auto newFile = selectedPreset.getParentDirectory().getChildFile(newName + ".uhbikchain");
                    if (xmlDoc->writeTo(newFile))
                    {
                        selectedPreset.deleteFile();
                        selectedPreset = newFile;
                    }
                }
                else
                {
                    xmlDoc->writeTo(selectedPreset);
                }

                // Update displays
                notesEditor.setText(notes);
                loadMetadataForPreset(selectedPreset);
                refresh();
            }
            delete alertWindow;
        }), true);
}
