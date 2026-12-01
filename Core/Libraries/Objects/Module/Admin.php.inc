<?php
/**
 * @brief AdminModule object.
 * <br />Sub module abstract library for admin modules.
 * @details Engine / Object Library
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre2
 * @date Creation: Dec 2020
 * @date Modification: Oct 2026
 * @copyright 2020 - 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */

namespace CaMykS2;

/**
 * AdminModule class.
 */
abstract class AdminModule extends Module {
    /**
     * Class constructor.
     * @param string $location
     * @return void
     */
    public function __construct($location) {
        /* Execute parent construct */
        parent::__construct($location);

        /* Override Module variables */
        $this->moduleType = 'Admin';
    }

    /**
     * Return button for admin control panel.
     * @return false|array
     */
    public function get_adminControlPanelButton(): false|array {
        return array(
            'title'         => $this->get_locale('PluginTitle'),
            'description'   => $this->get_locale('PluginDesc'),
            'icon'          => $this->get_fileURL('Identity/Icon.svg'),
            'category'      => 'other',
        );
    }
}
?>
