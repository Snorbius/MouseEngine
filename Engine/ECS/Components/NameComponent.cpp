#include "NameComponent.h"
#include "misc/cpp/imgui_stdlib.h"

NameComponent::NameComponent(std::string name)
{
    this->name = name;
}

std::string NameComponent::FetchSaveInfo()
{
    return name;
}

void NameComponent::OnImGui()
{
    ImGui::InputText("Name", &name);
}
