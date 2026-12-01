<?php
/**
 * @brief AdminPage template.
 * @details Plugin / Template engine
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre9
 * @date Creation: Feb 2020
 * @date Modification: Nov 2026
 * @copyright 2020 - 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */

namespace CaMykS2\Plugins\Templates\AdminPage;

use CaMykS2\Template;
use CaMykS2\HTMLPage;

/**
 * AdminPage class.
 */
final class AdminPage extends Template {

    /**
     * @var boolean $actionBarStatus
     * @brief Is the action bar displayed.
     */
    protected bool $actionBarStatus = false;

    /**
     * @var array $actionBarButtons
     * @brief List of buttons to be displayed in action bar
     */
    protected array $actionBarButtons = array();

    /**
     * @var string|null $headerLogo
     * @brief Cached header logo URL or file path.
     */
    protected ?string $headerLogo = null;

    /**
     * Class constructor.
     * @param string $location
     * @return void
     */
    public function __construct($location) {
        /* Execute parent construct */
        parent::__construct($location);
    }

    /* Override Plugin methods */

    /**
     * Initialise object.
     * @param array $params
     * @return void
     */
    public function initialise($params=array()): void {
        global $CaMykS;
        parent::initialise($params);

        /* Load locales */
        $this->load_locales();

        /* Set up title on HTML page */
        $CaMykS->HTMLPage->set_pageInformation($this->get_headerTitle());

        if ($CaMykS->mode !== CAMYKS_MODE_INSTALL) {
            /* Load master scripts */
            $CaMykS->load_CaMykSJSScript();

            /* Load plugin scripts */
            $this->add_JSFile('AdminPage.js?v=1.0pre1', array('async'=>''));
            $this->add_JSFile('Locales/AdminPage.'.$CaMykS->get_currentLanguageValue().'.js?v=1.0pre0', array('async'=>''));
            $this->add_JSScript('AdminPage.set_param("LogoutURL", "'.$this->get_logoutLink().'");', true, 'Load');
            $this->add_JSScript('AdminPage.initialise();', true, 'Load');
        }
    }

    /* Public methods */

    /**
     * Enable action bar display.
     * @return void
     */
    public function enable_actionBar(): void {
        $this->actionBarStatus = true;
    }

    /**
     * Add a button to action bar
     * @param array $button
     * @return void
     */
    public function add_actionBarButton($button): void {
        $this->actionBarButtons[] = $button;
    }

    /* Protected methods */

    /**
     * Check has a logo to display in header.
     * @return boolean result
     */
    protected function has_logo(): bool {
        return ($this->get_headerLogo() !== '');
    }

    /**
     * Return header logo URL (or file path in install mode).
     * Checks configured Admin_HeaderLogoFile first, then looks for a banner inside the website AdminPage folder.
     * @return string
     */
    protected function get_headerLogo(): string {
        global $CaMykS;

        /* Return cached value if already resolved */
        if (!is_null($this->headerLogo))
            return $this->headerLogo;

        /* Check configured header logo */
        $logo = $CaMykS->get_configValue('Admin_HeaderLogoFile');
        if (!is_null($logo) and $logo !== '') {
            if ($CaMykS->mode === CAMYKS_MODE_ADMIN and !preg_match('/^(https?:\/\/|\/)/i', $logo)) {
                $candidates = array(
                    'Plugins/Templates/AdminPage/Images/'.$logo,
                    'Plugins/Templates/AdminPage/'.$logo,
                    $logo,
                );
                foreach ($candidates as $candidate) {
                    if ($CaMykS->check_websiteFileExists($candidate)) {
                        $this->headerLogo = $CaMykS->get_websiteFileURL($candidate);
                        return $this->headerLogo;
                    }
                }
            }
            $this->headerLogo = $logo;
            return $this->headerLogo;
        }

        /* In admin mode, search for a banner strictly inside the website AdminPage folder */
        if ($CaMykS->mode === CAMYKS_MODE_ADMIN) {
            $folders = array(
                'Plugins/Templates/AdminPage/Images/',
                'Plugins/Templates/AdminPage/',
            );
            $names = array('Banner', 'banner');
            $extensions = array('svg', 'png', 'webp', 'jpg', 'jpeg', 'gif');

            foreach ($folders as $folder) {
                foreach ($names as $name) {
                    foreach ($extensions as $ext) {
                        $relativePath = $folder.$name.'.'.$ext;
                        if ($CaMykS->check_websiteFileExists($relativePath)) {
                            $this->headerLogo = $CaMykS->get_websiteFileURL($relativePath);
                            return $this->headerLogo;
                        }
                    }
                }
            }
        }

        /* No logo found */
        $this->headerLogo = '';
        return $this->headerLogo;
    }

    /**
     * Return header title (plain text for page title and alt attributes).
     * @return string
     */
    protected function get_headerTitle(): string {
        global $CaMykS;

        switch ($CaMykS->mode) {
            case CAMYKS_MODE_ADMIN:
                /* Admin mode */
                $title = $this->get_locale('HeaderTitle');
                $siteTitle = trim((string)$CaMykS->get_configValue('Website_Title'));
                return $siteTitle !== '' ? $title.' - '.$siteTitle : $title;
            case CAMYKS_MODE_MANAGER:
                /* Manager mode */
                return $CaMykS->get_locale('TemplateHeaderTitle', 'CaMykSManager');
            case CAMYKS_MODE_INSTALL:
                /* Install mode */
                return $CaMykS->get_locale('TemplateHeaderTitle', 'CaMykSInstaller');
        }

        /* Return default value */
        return '';
    }

    /**
     * Return main banner title displayed next to the CaMykS logo.
     * @return string
     */
    protected function get_headerBannerTitle(): string {
        global $CaMykS;

        switch ($CaMykS->mode) {
            case CAMYKS_MODE_ADMIN:
                return $this->get_locale('HeaderTitle');
            case CAMYKS_MODE_MANAGER:
                return $CaMykS->get_locale('TemplateHeaderTitle', 'CaMykSManager');
            case CAMYKS_MODE_INSTALL:
                return $CaMykS->get_locale('TemplateHeaderTitle', 'CaMykSInstaller');
        }

        return '';
    }

    /**
     * Return banner subtitle displayed under the main banner title (e.g. website name in admin mode).
     * @return string
     */
    protected function get_headerBannerSubtitle(): string {
        global $CaMykS;

        if ($CaMykS->mode === CAMYKS_MODE_ADMIN)
            return trim((string)$CaMykS->get_configValue('Website_Title'));

        return '';
    }

    /**
     * Return home link.
     * @return string
     */
    protected function get_homeLink(): string {
        global $CaMykS;

        switch ($CaMykS->mode) {
            case CAMYKS_MODE_ADMIN:
                /* Admin mode */
                return dirname(client_getCurrentURL()).'/'.$CaMykS->get_configValue('Admin_EntryPoint', 'admin.php');
            case CAMYKS_MODE_MANAGER:
                /* Manager mode */
                return $CaMykS->currentModule ? $CaMykS->currentModule->get_homeLink() : '';
            case CAMYKS_MODE_INSTALL:
                /* Install mode */
                return '';
        }

        /* Default result */
        return '';
    }

    /**
     * Return logout link.
     * @return string
     */
    protected function get_logoutLink(): string {
        global $CaMykS;

        switch ($CaMykS->mode) {
            case CAMYKS_MODE_ADMIN:
                /* Admin mode */
                return dirname(client_getCurrentURL()).'/'.$CaMykS->get_configValue('Admin_EntryPoint', 'admin.php').'?AdminAction=Logout';
            case CAMYKS_MODE_MANAGER:
                /* Manager mode */
                return $CaMykS->currentModule ? $CaMykS->currentModule->get_logoutLink() : '';
            case CAMYKS_MODE_INSTALL:
                /* Install mode */
                return '';
        }

        /* Default result */
        return '';
    }
}
?>
