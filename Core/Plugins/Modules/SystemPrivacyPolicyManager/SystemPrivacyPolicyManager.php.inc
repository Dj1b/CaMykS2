<?php
/**
 * @brief SystemPrivacyPolicyManager admin module.
 * <br />Module to manage privacy policies in the website.
 * @details Plugin / Module Engine
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre2
 * @date Creation: Jun 2021
 * @date Modification: Nov 2026
 * @copyright 2021 - 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */

namespace CaMykS2\Plugins\Modules\SystemPrivacyPolicyManager;

use CaMykS2\AdminModule;

/**
 * SystemPrivacyPolicyManager class.
 */
final class SystemPrivacyPolicyManager extends AdminModule {
    /**
     * Class constructor.
     * @param string $location
     * @return void
     */
    public function __construct($location) {
        /* Execute parent construct */
        parent::__construct($location);

        /* Define libraries */
        $this->libraries = array('Configuration', 'SiteIdentity');
    }

    /* Mark: Admin control panel methods */

    /**
     * Return button for admin control panel.
     * @return false|array
     */
    public function get_adminControlPanelButton(): false|array {
        return array(
            'title'         => $this->get_locale('PluginTitle'),
            'description'   => $this->get_locale('PluginDesc'),
            'icon'          => $this->get_fileURL('Identity/Icon.svg'),
            'category'      => 'monitoring',
        );
    }
}
?>
