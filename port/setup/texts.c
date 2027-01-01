#include "texts.h"

#include "../language.h"

#include <string.h>

// tools/make_installer_letters.py draws the letters used here. Run it again after a change.
static const char *const s_Texts[][LANGUAGE_COUNT] = {
    // Titles and buttons
    {"Your game", "ゲームディスク", "游戏镜像"},
    {"Languages", "言語", "语言"},
    {"Extras", "オプション", "附加选项"},
    {"Advanced", "詳細設定", "高级"},
    {"Installing", "インストール中", "正在安装"},
    {"Ready", "準備完了", "准备完成"},
    {"Your monitor", "モニター", "显示器"},
    {"Problem", "エラー", "错误"},
    {"Back", "戻る", "返回"},
    {"Next", "次へ", "下一步"},
    {"Install", "インストール", "安装"},
    {"Cancel", "キャンセル", "取消"},
    {"Play", "ゲーム開始", "开始游戏"},
    {"OK", "OK", "确定"},
    {"Report a problem", "不具合を報告", "报告问题"},
    {"Choose...", "選択...", "选择..."},
    {"On", "オン", "开"},
    {"Off", "オフ", "关"},
    // The disc image
    {"Choose your own disc image (.iso) of Fate/Extra CCC: the Japanese game, or one with the English or Chinese translation already in it. You can also "
     "drop the file on this window. About 1 GB is copied. After that the image is not needed any more.",
        "お手持ちの「フェイト／エクストラ CCC」のディスクイメージ（.iso）を選択してください。日本語版と、英語または中国語に翻訳済みのものが使えます。"
        "このウィンドウにファイルをドロップすることもできます。約1GBがコピーされ、その後イメージは不要です。",
        "请选择您自己的《Fate/EXTRA CCC》光盘镜像（.iso）：日文版，或者已经包含英文或中文翻译的版本。也可以把文件拖到这个窗口上。将会复制约1GB的数据，之后不再需要镜像。"},
    {"Disc image", "ディスクイメージ", "光盘镜像"},
    {"Japanese game", "日本語版", "日文版"},
    {"English game", "英語版", "英文版"},
    {"This disc image has only English. To switch between both languages in the game, choose the original Japanese disc image here and then the ZIP file "
     "of the English patch. You can also add Japanese later: drop the Japanese disc image on the program.",
        "このディスクイメージには英語版しか入っていません。ゲーム内で日本語にも切り替えるには、ここで元の日本語版のイメージを選び、次に英語パッチのZIPファイルを"
        "追加してください。後から日本語版のイメージをプログラムにドロップして追加することもできます。",
        "这个镜像只包含英文。如果想在游戏中切换日文和英文，请在这里选择原版日文镜像，然后添加英文补丁的ZIP文件。也可以以后再添加日文：把日文镜像拖到程序上即可。"},
    {"This disc image has only Chinese. To switch between languages in the game, choose the original Japanese disc image here, and this one on the next "
     "page. You can also add Japanese later: drop the Japanese disc image on the program.",
        "このディスクイメージには中国語版しか入っていません。ゲーム内で言語を切り替えるには、ここで元の日本語版のイメージを選び、次のページでこのイメージを"
        "追加してください。後から日本語版のイメージをプログラムにドロップして追加することもできます。",
        "这个镜像只包含中文。如果想在游戏中切换语言，请在这里选择原版日文镜像，然后在下一页添加这个镜像。也可以以后再添加日文：把日文镜像拖到程序上即可。"},
    {"Chinese game", "中国語版", "中文版"},
    // Languages
    {"Chinese version (.iso)", "中国語版（.iso）", "中文版（.iso）"},
    {"This is the Japanese game. English needs the ZIP file of the English patch, Chinese a disc image of the Chinese version. You can then change the language in the game.",
        "日本語版です。英語には英語パッチのZIPファイル、中国語には中国語版のイメージが必要です。追加するとゲーム内で言語を変更できます。",
        "这是日文版。添加英文需要英文补丁的ZIP文件，添加中文需要中文版的光盘镜像。之后可以在游戏中切换语言。"},
    {"This is the Japanese game, but not the unchanged disc version. The English patch does not fit it. For English, use an image of the disc, or one "
     "with the patch already in it.",
        "日本語版ですが、未変更のディスク版ではないため、英語パッチは適用できません。"
        "英語で遊ぶには、ディスク版か、パッチ適用済みのイメージが必要です。",
        "这是日文版，但不是未修改的光盘版，因此不能使用英文补丁。如需英文，请使用光盘版镜像，或者已经打好补丁的镜像。"},
    {"The executable on this image cannot be read. Please choose a decrypted EBOOT.BIN of the game, which PPSSPP can write.",
        "このイメージの実行ファイルを読み込めません。PPSSPPで書き出した復号済みのEBOOT.BINを選択してください。",
        "无法读取这个镜像中的执行文件。请选择已解密的EBOOT.BIN，可以用PPSSPP导出。"},
    {"English patch (.zip)", "英語パッチ（.zip）", "英文补丁（.zip）"},
    {"Download the English patch", "英語パッチをダウンロード", "下载英文补丁"},
    {"Executable (EBOOT.BIN)", "実行ファイル（EBOOT.BIN）", "执行文件（EBOOT.BIN）"},
    {"Chosen", "選択済み", "已选择"},
    {"Nero calls you", "「奏者」の英訳", "尼禄对你的称呼"},
    {"Spelling of Meltlilith", "メルトリリスの英語表記", "Meltlilith的拼写"},
    {"Small letters for a real PSP", "PSP実機向けの小さいルビ", "PSP实机用的小号注音"},
    // Extras
    {"All of this is optional.", "すべて任意です。", "以下均为可选项。"},
    {"HD texture pack (.zip)", "HDテクスチャパック（.zip）", "高清纹理包（.zip）"},
    {"Shortcut on the desktop", "デスクトップにショートカット", "桌面快捷方式"},
    {"Tell me when a new version is out", "新しいバージョンをお知らせ", "有新版本时提示"},
    {"Advanced...", "詳細設定...", "高级..."},
    {"Files for making mods. They are written as ZIP files into the folder \"modding\" and are not needed for playing.",
        "MOD制作用のファイルです。「modding」フォルダーにZIPファイルとして書き出されます。プレイには必要ありません。",
        "用于制作MOD的文件。会以ZIP文件的形式写入“modding”文件夹，游玩时不需要。"},
    {"Pictures and music (1.3 GB)", "画像と音楽（1.3GB）", "图片和音乐（1.3GB）"},
    {"Voices (7.4 GB)", "音声（7.4GB）", "语音（7.4GB）"},
    // The end
    {"The game is installed. \"PC SETTINGS\" in the options of the game has everything for this version. To remove the game, delete its folder. Your "
     "saves are in it too, in \"save\".",
        "インストールが完了しました。PC版の設定は、ゲーム内オプションの「PC SETTINGS」で変更できます。"
        "削除するときはゲームのフォルダーを削除してください。セーブデータも同じ場所の「save」にあります。",
        "游戏已安装完成。PC版的设置在游戏选项的“ＰＣ设置”中。如需删除游戏，请删除它的文件夹。存档也在其中的“save”文件夹里。"},
    {"The game is installed. \"MAC SETTINGS\" in the options of the game has everything for this version. To remove the game, delete the app and "
     "the folder \"Library/Application Support/Fate Extra CCC\" of your home folder. Your saves are in it too, in \"save\".",
        "インストールが完了しました。Mac版の設定は、ゲーム内オプションの「MAC SETTINGS」で変更できます。"
        "削除するときはアプリと、ホームフォルダーの「Library/Application Support/Fate Extra CCC」を削除してください。セーブデータも同じ場所の「save」にあります。",
        "游戏已安装完成。Mac版的设置在游戏选项的“Ｍａｃ设置”中。如需删除游戏，请删除应用和个人文件夹中的“Library/Application Support/Fate Extra CCC”。"
        "存档也在其中的“save”文件夹里。"},
    {"The shortcut could not be made.", "ショートカットを作成できませんでした。", "无法创建快捷方式。"},
    {"Your monitor is not 16:9, the shape this game was made for. Do you want to fill the whole screen? 16:9 is recommended. You can change this "
     "later in the PC SETTINGS.",
        "お使いのモニターは16:9ではありません。画面全体に表示しますか？16:9がおすすめです。後から「PC SETTINGS」で変更できます。",
        "您的显示器不是本作原本的16:9。要让画面铺满整个屏幕吗？推荐使用16:9。以后可以在“ＰＣ设置”中更改。"},
    {"Your monitor is not 16:9, the shape this game was made for. Do you want to fill the whole screen? 16:9 is recommended. You can change this "
     "later in the MAC SETTINGS.",
        "お使いのモニターは16:9ではありません。画面全体に表示しますか？16:9がおすすめです。後から「MAC SETTINGS」で変更できます。",
        "您的显示器不是本作原本的16:9。要让画面铺满整个屏幕吗？推荐使用16:9。以后可以在“Ｍａｃ设置”中更改。"},
    {"Fill the screen", "画面全体", "铺满屏幕"},
    {"The web page could not be opened.", "ウェブページを開けませんでした。", "无法打开网页。"},
    // While it works
    {"Installing the game's data", "ゲームデータをインストールしています", "正在安装游戏数据"},
    {"Installing the English version", "英語版をインストールしています", "正在安装英文版"},
    {"Installing the Chinese version", "中国語版をインストールしています", "正在安装中文版"},
    {"Copying the texture pack", "テクスチャパックをコピーしています", "正在复制纹理包"},
    {"Unpacking the pictures for modding", "MOD用の画像を書き出しています", "正在导出MOD用的图片"},
    {"Unpacking the music for modding", "MOD用の音楽を書き出しています", "正在导出MOD用的音乐"},
    {"Unpacking the voices for modding", "MOD用の音声を書き出しています", "正在导出MOD用的语音"},
    {"Unpacking the files for modding", "MOD用のファイルを書き出しています", "正在导出MOD用的文件"},
    // Problems
    {"The installation was cancelled.", "インストールをキャンセルしました。", "安装已取消。"},
    {"Unpacking was cancelled.", "書き出しをキャンセルしました。", "导出已取消。"},
    {"This is not the disc image of the Japanese Fate/Extra CCC (NPJH-50505).", "日本版「フェイト／エクストラ CCC」（NPJH-50505）のディスクイメージではありません。",
        "这不是日版《Fate/EXTRA CCC》（NPJH-50505）的光盘镜像。"},
    {"This disc image is incomplete: a file of the game is missing.", "ディスクイメージが不完全です。ゲームのファイルが足りません。", "光盘镜像不完整，缺少游戏文件。"},
    {"GAME.DNS on this disc image is encrypted in an unknown way. Is it an unchanged image of your game?",
        "このディスクイメージのGAME.DNSは、対応していない方法で暗号化されています。未変更のイメージですか？",
        "这个镜像中的GAME.DNS使用了未知的加密方式。这是未修改的镜像吗？"},
    {"GAME.DNS cannot be read. Is it still encrypted on this disc image?", "GAME.DNSを読み込めません。暗号化されたままではありませんか？",
        "无法读取GAME.DNS。它在这个镜像中是否仍处于加密状态？"},
    {"The data folder next to the program cannot be written to.", "プログラムと同じ場所のdataフォルダーに書き込めません。", "无法写入程序旁边的data文件夹。"},
    {"The disc image cannot be read to its end. It may be damaged.", "ディスクイメージを最後まで読み込めません。破損している可能性があります。",
        "无法完整读取光盘镜像，文件可能已损坏。"},
    {"The data could not be written. Is the drive full? The game needs about 1 GB.",
        "データを書き込めませんでした。ドライブの空き容量を確認してください。約1GB必要です。",
        "无法写入数据。磁盘空间是否已满？游戏大约需要1GB。"},
    {"The data could not be written. Is the drive full? A translation needs about 160 MB.",
        "データを書き込めませんでした。ドライブの空き容量を確認してください。翻訳には約160MB必要です。",
        "无法写入数据。磁盘空间是否已满？一种翻译大约需要160MB。"},
    {"The installed data cannot be read.", "インストール済みのデータを読み込めません。", "无法读取已安装的数据。"},
    {"For the Japanese version, the Japanese disc image is needed first.", "日本語版には、先に日本語版のディスクイメージが必要です。", "如需日文版，请先安装日文版光盘镜像。"},
    {"For the English version, please choose the disc image with the patch, or the ZIP file of the patch, instead.",
        "英語版には、パッチ適用済みのディスクイメージか、パッチのZIPファイルを選択してください。",
        "如需英文版，请选择已打补丁的光盘镜像，或者补丁的ZIP文件。"},
    {"For the Chinese version, please choose its disc image instead.", "中国語版には、そのディスクイメージを選択してください。", "如需中文版，请选择它的光盘镜像。"},
    {"To add a second language, please install the original Japanese disc image first.",
        "言語を追加するには、先に元の日本語版ディスクイメージのインストールが必要です。", "要添加第二种语言，请先安装原版日文光盘镜像。"},
    {"For the English patch, please install the original Japanese disc image first.",
        "英語パッチには、先に元の日本語版ディスクイメージのインストールが必要です。",
        "使用英文补丁前，请先安装原版日文光盘镜像。"},
    {"The English patch only fits the disc version, and the installed game is another one, such as that of the PlayStation Store.",
        "英語パッチはディスク版専用です。インストールされているのはPlayStation Store版など、別のバージョンです。",
        "英文补丁只适用于光盘版，而已安装的是其他版本，例如PlayStation Store版。"},
    {"This English patch cannot be used. It has to be version 1.0 for Fate/Extra CCC, from December 2023.",
        "この英語パッチは使用できません。2023年12月公開の「CCC」用バージョン1.0が必要です。",
        "无法使用这个英文补丁。需要2023年12月发布的《CCC》用1.0版。"},
    {"This executable is still encrypted. Please choose a decrypted one.", "この実行ファイルは暗号化されています。復号済みのものを選択してください。",
        "这个执行文件仍处于加密状态，请选择已解密的文件。"},
    {"This executable belongs to another version of the game. It has to be the one of the Japanese disc (NPJH-50505), unchanged.",
        "別のバージョンの実行ファイルです。日本版ディスク（NPJH-50505）の、変更されていないものが必要です。",
        "这个执行文件属于其他版本的游戏。需要日版光盘（NPJH-50505）中未修改的文件。"},
    {"This file is no disc image (.iso), no decrypted executable of the game (EBOOT.BIN), no texture pack and no English patch (.zip).",
        "対応していないファイルです。ディスクイメージ（.iso）、復号済みの実行ファイル（EBOOT.BIN）、テクスチャパックか英語パッチ（.zip）を選択してください。",
        "不支持这个文件。请选择光盘镜像（.iso）、已解密的执行文件（EBOOT.BIN）、纹理包或英文补丁（.zip）。"},
    {"This file does not belong here.", "ここでは使えないファイルです。", "这个文件不能在这里使用。"},
    {"The report could not be written.", "報告用のファイルを書き込めませんでした。", "无法写入报告文件。"},
    {"The mods folder next to the program cannot be written to.", "プログラムと同じ場所のmodsフォルダーに書き込めません。", "无法写入程序旁边的mods文件夹。"},
    {"The texture pack cannot be read to its end.", "テクスチャパックを最後まで読み込めません。", "无法完整读取纹理包。"},
    {"The texture pack could not be written. Is the drive full?", "テクスチャパックを書き込めませんでした。ドライブの空き容量を確認してください。",
        "无法写入纹理包。磁盘空间是否已满？"},
    {"The files for modding could not be written. Is the drive full?", "MOD用のファイルを書き込めませんでした。ドライブの空き容量を確認してください。",
        "无法写入MOD用的文件。磁盘空间是否已满？"},
};

const char *Texts_Get(const char *english)
{
    static const int columns[LANGUAGE_COUNT] = {1, 0, 2};
    const int column = columns[Language_Get()];
    size_t i;
    for (i = 0; column && i < sizeof(s_Texts) / sizeof(s_Texts[0]); i++) {
        if (!strcmp(s_Texts[i][0], english))
            return s_Texts[i][column];
    }
    return english;
}
