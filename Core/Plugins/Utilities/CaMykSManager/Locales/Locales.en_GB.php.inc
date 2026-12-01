<?php
/**
 * @brief CaMykSManager plugin, english dictionary.
 * @details Plugin / Dictionary
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre1
 * @date Creation: Dec 2026
 * @date Modification: Dec 2026
 * @copyright 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */
$locales = array(
    /* Header title */
    'TemplateHeaderTitle' => 'Website Manager',

    /* Simple words */
    'Password' => 'Password',

    /* Buttons */
    'Action_Retry' => 'Retry',
    'Action_SiteList' => 'Website list',
    'Action_ConfigureCaMykS2' => 'Configure CaMykS 2',
    'Action_CaMykS2Information' => 'CaMykS 2 Server',
    'Action_CloseWindow' => 'Close window',
    'Action_Update' => 'Update',
    'Action_CheckIntegrity' => 'Check integrity',
    'Action_ResetOpcodeCache' => 'Clear OpCode cache',

    /* Folder types */
    'File' => 'File',
    'Folder' => 'Folder',
    'CaMykSv1Engine' => 'CaMykS v1',
    'CaMykSv2Engine' => 'CaMykS v2',
    'CaMykSv1Site' => 'CaMykS v1 Website',
    'CaMykSv2Site' => 'CaMykS v2 Website',
    'NoCaMykSSite' => 'Other website',

    /* No password defined error interface */
    'Error_NoPasswordDefined_Title' => 'No password defined!',
    'Error_NoPasswordDefined_Content' => 'For security reasons, the website manager is not accessible until a password has been defined. Open the "Manager" configuration file located in the "Configuration" folder, insert a password in the "Manager_Password" variable, and reload the page.',

    /* Password saving error interface */
    'Error_CantSavePassword_Title' => 'Error while saving password.',
    'Error_CantSavePassword_Content' => 'Check that your web server has permissions to write configuration files before retrying.',

    /* Error on visiting or opening admin website */
    'Error_CantVisitNonCaMykSWebsites_Title' => 'Unable to visit website',
    'Error_CantVisitNonCaMykSWebsites_Content' => 'To visit the website, the specified folder must be valid and correspond to a website powered by CaMykS (version 1 or 2).',

    /* Login interface */
    'Login_Title' => 'Sign in',
    'Login_Content' => '',
    'Login_Access' => 'Access',
    'Login_ConnectionNotSecured' => 'Warning: Your connection is not secure. By logging in, your password will be sent in plain text to the server.',

    /* Site list interface */
    'SiteList_ServerNameX' => 'Server %s',
    'SiteList_NewCaMykSv2WebsiteInX' => 'New CaMykS 2 website in %s',
    'SiteList_NewFolderInX' => 'New folder in %s',
    'SiteList_VisitWebsite' => 'Visit website',
    'SiteList_AccessWebsiteAdmin' => 'Access website administration',
    'SiteList_ViewWebsiteInfo' => 'Display website information',

    /* Site list information panel */
    'SiteList_InfoPanel_GeneralInfo' => 'General information',
    'SiteList_InfoPanel_Title' => 'Title',
    'SiteList_InfoPanel_Version' => 'Version',
    'SiteList_InfoPanel_URL' => 'URL',
    'SiteList_InfoPanel_Engine' => 'Engine',
    'SiteList_InfoPanel_InstallationMode' => 'Installation mode',
    'SiteList_InfoPanel_Status' => 'Status',
    'SiteList_InfoPanel_Author' => 'Author',
    'SiteList_InfoPanel_VisitMode' => 'Visit',
    'SiteList_InfoPanel_SSL' => 'SSL',
    'SiteList_InfoPanel_Languages' => 'Languages',
    'SiteList_InfoPanel_AdminMode' => 'Administration',
    'SiteList_InfoPanel_EntryPoint' => 'Entry point',
    'SiteList_InfoPanel_EditionLanguages' => 'Edition languages',
    'SiteList_InfoPanel_Database' => 'Database',
    'SiteList_InfoPanel_DatabaseDriver' => 'Driver',
    'SiteList_InfoPanel_DatabaseName' => 'Name',
    'SiteList_InfoPanel_DatabaseServer' => 'Server',
    'SiteList_InfoPanel_DatabaseUser' => 'User',
    'SiteList_InfoPanel_DatabasePrefix' => 'Table prefix',

    /* Site list create folder and site messages */
    'SiteList_Error_FolderNameIsNotValid' => 'Folder name is not valid.',
    'SiteList_Error_FolderAlreadyExists' => 'A folder with this name already exists.',
    'SiteList_Error_CantCreateFolder' => 'Unable to create folder.',
    'SiteList_FolderCreated' => 'Folder created.',
    'SiteList_Error_CantCreateSite' => 'Unable to create website.',
    'SiteList_Error_CantEditSiteConfiguration' => 'Unable to edit website configuration.',
    'SiteList_SiteCreated' => 'CaMykS 2 website created.',

    /* Information panel interface */
    'Information_CurrentVersion' => 'Current version',
    'Information_LatestVersion' => 'Latest version',
    'Information_Server' => 'Server',
    'Information_WebServer' => 'Web server',
    'Information_Modules_Required' => 'Required modules',
    'Information_Modules_Recommended' => 'Recommended modules',
    'Information_Modules_Dependences' => 'Dependent modules for libraries',
    'Information_PHP' => 'PHP',
    'Information_AvailableDatabaseDrivers' => 'Database connectors',

    /* ResetOpcodeCache */
    'ResetOpcodeCache_Success' => 'OpCode cache cleared successfully.',
    'ResetOpcodeCache_Error' => 'An error occurred while clearing the OpCode cache.',

    /* Configuration panel interface */
    'Configuration_ManagerSettings' => 'Website Manager',
    'Configuration_EngineSettings' => 'CaMykS Engine',
    'Configuration_VisitSettings' => 'Visit mode',
    'Configuration_AdminSettings' => 'Admin mode',
    'Configuration_DatabaseSettings' => 'Database',
    'Configuration_DefaultPluginsSettings' => 'Default plugins',
    'Configuration_DefaultPlugin_AdminLogin' => 'Admin login',
    'Configuration_DefaultPlugin_AdminControlPanel' => 'Admin control panel',
    'Configuration_DefaultPlugin_AdminFileManager' => 'File manager',
    'Configuration_DefaultPlugin_NotificationSender' => 'Notification sender',
    'Configuration_DefaultPlugin_Captcha' => 'Captcha protection',
    'Configuration_DefaultPlugin_SpamFilter' => 'Spam filter',
    'Configuration_NoneTitle' => 'Select a section to configure.',

    /* Configuration panel all interface */
    'Configuration_Edit' => 'Edit configuration',
    'Configuration_Parameters' => 'Parameters',

    /* Configuration Manager panel interface */
    'Configuration_EditManagerPassword' => 'Change password',
    'Configuration_Language' => 'Language',
    'Configuration_DefaultLanguage' => 'Default language',
    'Configuration_DefaultLanguageAutomatic' => 'Automatic',
    'Configuration_Theme' => 'Theme',
    'Configuration_ThemeAutomatic' => 'Automatic',
    'Configuration_SiteList' => 'Website list',
    'Configuration_SiteListPath' => 'Root folder',
    'Configuration_SiteListSearchLevel' => 'Search depth',
    'Configuration_SiteListHiddenFiles' => 'Display hidden files',
    'Configuration_SiteListHiddenFilesNone' => 'None',
    'Configuration_SiteListHiddenFolders' => 'Display hidden folders',
    'Configuration_SiteListHiddenFoldersNone' => 'None',
    'Configuration_Security' => 'Security',
    'Configuration_SSLEnabled' => 'Enable SSL',
    'Configuration_RestrainedIPs' => 'Restricted IP addresses',
    'Configuration_RestrainedIPsNone' => 'None',

    /* Configuration Admin/Visit panel interface */
    'Configuration_LanguagesUndefined' => 'Undefined',
    'Configuration_ThemeUndefined' => 'Undefined',
    'Configuration_SSLUndefined' => 'Undefined',

    /* Configuration Admin panel interface */
    'Configuration_EntryPointUndefined' => 'Undefined',
    'Configuration_KeepAliveUndefined' => 'Undefined',
    'Configuration_SaveModeUndefined' => 'Undefined',

    /* Configuration Visit panel interface */
    'Configuration_TemplateUndefined' => 'Undefined',

    /* Configuration Database panel interface */
    'Configuration_DriverUndefined' => 'Undefined',
    'Configuration_HostUndefined' => 'Undefined',
    'Configuration_LoginUndefined' => 'Undefined',
    'Configuration_PasswordUndefined' => 'Undefined',
    'Configuration_PortAutomatic' => 'Automatic',
    'Configuration_CharsetAutomatic' => 'Automatic',
    'Configuration_SecureUndefined' => 'Undefined',
    'Configuration_TablePrefixUndefined' => 'Undefined',
);
?>
