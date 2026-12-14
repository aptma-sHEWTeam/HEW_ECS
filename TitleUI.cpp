/**
 * @file TitleUI.cpp
 * @brief タイトルメニューと進行初期化の確認画面
 */
#include "pch.h"
#include "scenes/Game.h"
#include "scenes/Title.h"
#include "systems/UISystem.h"
#include "graphics/TextSystem.h"
#include "components/CountUIComponent.h"
#include "components/UIImageComponents.h"
#include "config/ConfigVar.h"
#include "animation/Animation.h"



void TitleScene::CreateTextNormalFormats() {
    TextSystem::TextFormat normal;
    normal.fontSize = 100.0f;
    normal.fontFamily = L"Meiryo";
    normal.alignment = DWRITE_TEXT_ALIGNMENT_LEADING;
    textSystem_.CreateTextFormat("hud", normal);

    TextSystem::TextFormat confirm;
    confirm.fontFamily = L"Meiryo";
    confirm.fontSize = 32.0f;
    confirm.alignment = DWRITE_TEXT_ALIGNMENT_CENTER;
    confirm.paragraphAlignment = DWRITE_PARAGRAPH_ALIGNMENT_CENTER;
    textSystem_.CreateTextFormat("restart", confirm);
}

/** @brief 進行の初期化範囲と現在の選択を表示する。 */
void TitleScene::DrawRestartConfirmation() {
    textSystem_.BeginDraw();
    textSystem_.FillRect(0, 0, 1280, 720, {0.0f, 0.0f, 0.0f, 0.75f});
    TextSystem::TextParams label;
    label.formatId = "restart";
    label.width = 1280.0f;
    label.height = 100.0f;
    label.y = 192.0f;
    label.text = L"ステージの進行を初期化しますか？\n死亡回数の記録は残ります。";
    textSystem_.DrawText(label);

    const DirectX::XMFLOAT4 selected{1.0f, 0.85f, 0.2f, 1.0f};
    const DirectX::XMFLOAT4 normal{1.0f, 1.0f, 1.0f, 1.0f};
    label.y = 336.0f;
    label.height = 60.0f;
    label.text = L"キャンセル";
    if (!restartSelected_) {
        label.color = selected;
        label.text = L"▶ キャンセル";
    }
    textSystem_.DrawText(label);
    label.y += label.height;
    label.color = normal;
    label.text = L"初期化する";
    if (restartSelected_) {
        label.color = selected;
        label.text = L"▶ 初期化する";
    }
    textSystem_.DrawText(label);
    textSystem_.EndDraw();
}

void TitleScene::CreateTitleSelectUI(World &world) {

    //title
    //UITransform crossTextTr;
    //crossTextTr.position = {500.0f, 100.0f};
    //crossTextTr.size = {300.0f, 50.0f};
    //crossTextTr.anchor = {0.0f, 0.0f};
    //crossTextTr.pivot = {0.0f, 0.0f};

    //UIText crossText{L"title"};
    //crossText.color = {1.0f, 1.0f, 1.0f, 1.0f};
    //crossText.formatId = "hud";

    //Entity crossTextEntity = world.Create()
    //                             .With<UITransform>(crossTextTr)
    //                             .With<UIText>(crossText)
    //                             .Build();

    //ownedEntities_.push_back(crossTextEntity);

    // タイトルロゴ
    UITransform titleLogoImgTr;
    titleLogoImgTr.position = {50.0f,10.0f};
    titleLogoImgTr.size = {640.0f, 420.0f};
    titleLogoImgTr.anchor = {0.0f,0.0f};
    titleLogoImgTr.pivot = {0.0f, 0.0f};

    UIImage titleLogoImg{L"./Assets/Textures/UI/TitleUI/titleLogo.png"};
    titleLogoImg.opacity = 1.0f;
    titleLogoImg.keepAspect = true;

    Entity titleLogoImageEntity = world.Create()
                                   .With<UITransform>(titleLogoImgTr)
                                   .With<UIImage>(titleLogoImg)
                                   .Build();

    ownedEntities_.push_back(titleLogoImageEntity);
   

    // START
    UITransform startImgTr;
    startImgTr.position = {50.0f, 440.0f};
    startImgTr.size = {300.0f, 300.0f};
    startImgTr.anchor = {0.0f, 0.0f};
    startImgTr.pivot = {0.0f, 0.0f};

     UIImage startImg{selectPaths[0]};
     startImg.opacity = 1.0f;
    startImg.keepAspect = true;

    Entity startImageEntity = world.Create()
                                      .With<UITransform>(startImgTr)
                                      .With<UIImage>(startImg)
                                      .Build();

    ownedEntities_.push_back(startImageEntity);
    baseMenuEntity_[0] = startImageEntity;

    // RESTART
    UITransform restartImgTr;
    restartImgTr.position = {50.0f, 520.0f};
    restartImgTr.size = {300.0f, 300.0f};
    restartImgTr.anchor = {0.0f, 0.0f};
    restartImgTr.pivot = {0.0f, 0.0f};

    UIImage restartImg{selectPaths[1]};
    restartImg.opacity = 1.0f;
    restartImg.keepAspect = true;

    Entity restartImageEntity = world.Create()
                                  .With<UITransform>(restartImgTr)
                                  .With<UIImage>(restartImg)
                                  .Build();

    ownedEntities_.push_back(restartImageEntity);
    baseMenuEntity_[1] = restartImageEntity;

    // EXIT
    UITransform exitImgTr;
    exitImgTr.position = {50.0f, 600.0f};
    exitImgTr.size = {300.0f, 300.0f};
    exitImgTr.anchor = {0.0f, 0.0f};
    exitImgTr.pivot = {0.0f, 0.0f};

    UIImage exitImg{selectPaths[2]};
    exitImg.opacity = 1.0f;
    exitImg.keepAspect = true;

    Entity exitImageEntity = world.Create()
                                  .With<UITransform>(exitImgTr)
                                  .With<UIImage>(exitImg)
                                  .Build();

    // 通常画像と選択画像
    ownedEntities_.push_back(exitImageEntity);
    baseMenuEntity_[2] = exitImageEntity;

    menuEntity_[0] = world.Create()
                         .With<UITransform>(startImgTr)
                         .With<UIImage>(startImg)
                         .Build();
    ownedEntities_.push_back(menuEntity_[0]);

     menuEntity_[1] = world.Create()
                          .With<UITransform>(restartImgTr)
                          .With<UIImage>(restartImg)
                          .Build();
    ownedEntities_.push_back(menuEntity_[1]);

     menuEntity_[2] = world.Create()
                          .With<UITransform>(exitImgTr)
                          .With<UIImage>(exitImg)
                          .Build();
    ownedEntities_.push_back(menuEntity_[2]);

    for (int i = 0; i < 3; ++i) {
        if (auto *hoverImg = world.TryGet<UIImage>(menuEntity_[i])) {
            hoverImg->filePath = normalPaths[i];
            hoverImg->opacity = (i == currentSelect) ? 1.0f : 0.0f;
        }
        if (auto *baseImg = world.TryGet<UIImage>(baseMenuEntity_[i])) {
            baseImg->opacity = (i == currentSelect) ? 0.0f : 1.0f;
        }
    }
}

